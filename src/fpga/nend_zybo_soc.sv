`timescale 1ns/1ps

// FPGA-facing NEND SoC for the original Digilent Zybo Z-7010 (XC7Z010).
// Instruction/data reads are asynchronous by design: keep the memories in
// distributed RAM/LUTRAM unless the CPU is changed to support memory latency.
module nend_zybo_soc #(
    parameter int IMEM_DEPTH = 2048,
    parameter int DMEM_DEPTH = 2048,
    parameter     FIRMWARE = "build/zybo/life.hex",
    parameter int BUTTON_DEBOUNCE_CYCLES = 250000,
    parameter bit USE_EXT_VIDEO_XY = 1'b0
) (
    input  logic        clk_i,
    input  logic        rst_ni,
    input  logic [3:0]  buttons_i,
    input  logic [3:0]  switches_i,
    input  logic [9:0]  ext_x_i = 10'd0,
    input  logic [9:0]  ext_y_i = 10'd0,
    input  logic        ext_active_i = 1'b0,
    output logic [3:0]  leds_o,
    output logic [4:0]  vga_r_o,
    output logic [5:0]  vga_g_o,
    output logic [4:0]  vga_b_o,
    output logic        vga_hs_o,
    output logic        vga_vs_o
);
    localparam logic [31:0] DMEM_BYTES      = DMEM_DEPTH * 4;
    localparam logic [31:0] MMIO_BASE       = 32'h4000_0000;
    localparam logic [31:0] GPIO_IN         = MMIO_BASE + 32'h0004;
    localparam logic [31:0] IRQ_ACK         = MMIO_BASE + 32'h0008;
    localparam logic [31:0] MTIME_LO        = MMIO_BASE + 32'h0010;
    localparam logic [31:0] MTIME_HI        = MMIO_BASE + 32'h0014;
    localparam logic [31:0] MTIMECMP_LO     = MMIO_BASE + 32'h0018;
    localparam logic [31:0] MTIMECMP_HI     = MMIO_BASE + 32'h001C;
    localparam logic [31:0] VIDEO_MODE      = MMIO_BASE + 32'h0100;
    localparam logic [31:0] VIDEO_VAL0      = MMIO_BASE + 32'h0104;
    localparam logic [31:0] VIDEO_VAL1      = MMIO_BASE + 32'h0108;
    localparam logic [31:0] VIDEO_VAL2      = MMIO_BASE + 32'h010C;
    localparam logic [31:0] VIDEO_TEXT_BASE = MMIO_BASE + 32'h0110;
    localparam logic [31:0] LIFE_BASE       = MMIO_BASE + 32'h1000;

    localparam int LIFE_W = 40;
    localparam int LIFE_H = 30;
    localparam int LIFE_CELLS = LIFE_W * LIFE_H;
    localparam int LIFE_BYTES = LIFE_CELLS * 4;
    localparam int IMEM_AW = $clog2(IMEM_DEPTH);
    localparam int DMEM_AW = $clog2(DMEM_DEPTH);
    localparam int DB_CNT_W = (BUTTON_DEBOUNCE_CYCLES < 2)
                            ? 1 : $clog2(BUTTON_DEBOUNCE_CYCLES);

    logic [31:0] pc, instr, daddr, dwdata, drdata;
    logic [3:0]  dwe;
    logic        dre, ebreak;

    logic        btn_meta_q, btn_sync_q;
    logic        btn_debounced_q, btn_debounced_last_q, btn_pending_q;
    logic [DB_CNT_W-1:0] btn_debounce_count_q;

    logic [63:0] mtime_q, mtimecmp_q;
    logic [1:0]  video_mode_q;
    logic [31:0] video_val0_q, video_val1_q, video_val2_q;
    logic [7:0]  video_text_q [0:31];
    logic [LIFE_CELLS-1:0] life_cells_q;

    (* rom_style = "distributed" *) logic [31:0] imem [0:IMEM_DEPTH-1];
    (* ram_style = "distributed" *) logic [31:0] dmem [0:DMEM_DEPTH-1];

    logic [29:0] pc_word, dmem_word;
    logic [10:0] life_index;
    logic [2:0]  text_word_index;
    logic [4:0]  text_char_base;
    logic        life_addr_valid, text_addr_valid;

    logic [9:0] x, y;
    logic       active;
    logic [4:0] red;
    logic [5:0] green;
    logic [4:0] blue;

    logic       text_region, text_pixel;
    integer     text_index, text_col, text_row;
    logic [34:0] text_glyph;
    logic [4:0]  text_row_bits;

    logic [9:0] bar0_top, bar1_top, bar2_top;
    integer i;

    // A compact 5x7 bitmap font for the status line used by all three apps.
    // Each 5-bit row is stored from top to bottom, leftmost pixel in bit 4.
    function automatic logic [34:0] font5x7(input logic [7:0] ch);
        begin
            case (ch)
                "A": font5x7 = {5'b01110,5'b10001,5'b10001,5'b11111,5'b10001,5'b10001,5'b10001};
                "B": font5x7 = {5'b11110,5'b10001,5'b10001,5'b11110,5'b10001,5'b10001,5'b11110};
                "C": font5x7 = {5'b01111,5'b10000,5'b10000,5'b10000,5'b10000,5'b10000,5'b01111};
                "D": font5x7 = {5'b11110,5'b10001,5'b10001,5'b10001,5'b10001,5'b10001,5'b11110};
                "E": font5x7 = {5'b11111,5'b10000,5'b10000,5'b11110,5'b10000,5'b10000,5'b11111};
                "F": font5x7 = {5'b11111,5'b10000,5'b10000,5'b11110,5'b10000,5'b10000,5'b10000};
                "G": font5x7 = {5'b01111,5'b10000,5'b10000,5'b10111,5'b10001,5'b10001,5'b01111};
                "H": font5x7 = {5'b10001,5'b10001,5'b10001,5'b11111,5'b10001,5'b10001,5'b10001};
                "I": font5x7 = {5'b11111,5'b00100,5'b00100,5'b00100,5'b00100,5'b00100,5'b11111};
                "J": font5x7 = {5'b00111,5'b00010,5'b00010,5'b00010,5'b10010,5'b10010,5'b01100};
                "K": font5x7 = {5'b10001,5'b10010,5'b10100,5'b11000,5'b10100,5'b10010,5'b10001};
                "L": font5x7 = {5'b10000,5'b10000,5'b10000,5'b10000,5'b10000,5'b10000,5'b11111};
                "M": font5x7 = {5'b10001,5'b11011,5'b10101,5'b10101,5'b10001,5'b10001,5'b10001};
                "N": font5x7 = {5'b10001,5'b11001,5'b10101,5'b10011,5'b10001,5'b10001,5'b10001};
                "O": font5x7 = {5'b01110,5'b10001,5'b10001,5'b10001,5'b10001,5'b10001,5'b01110};
                "P": font5x7 = {5'b11110,5'b10001,5'b10001,5'b11110,5'b10000,5'b10000,5'b10000};
                "Q": font5x7 = {5'b01110,5'b10001,5'b10001,5'b10001,5'b10101,5'b10010,5'b01101};
                "R": font5x7 = {5'b11110,5'b10001,5'b10001,5'b11110,5'b10100,5'b10010,5'b10001};
                "S": font5x7 = {5'b01111,5'b10000,5'b10000,5'b01110,5'b00001,5'b00001,5'b11110};
                "T": font5x7 = {5'b11111,5'b00100,5'b00100,5'b00100,5'b00100,5'b00100,5'b00100};
                "U": font5x7 = {5'b10001,5'b10001,5'b10001,5'b10001,5'b10001,5'b10001,5'b01110};
                "V": font5x7 = {5'b10001,5'b10001,5'b10001,5'b10001,5'b10001,5'b01010,5'b00100};
                "W": font5x7 = {5'b10001,5'b10001,5'b10001,5'b10101,5'b10101,5'b10101,5'b01010};
                "X": font5x7 = {5'b10001,5'b10001,5'b01010,5'b00100,5'b01010,5'b10001,5'b10001};
                "Y": font5x7 = {5'b10001,5'b10001,5'b01010,5'b00100,5'b00100,5'b00100,5'b00100};
                "Z": font5x7 = {5'b11111,5'b00001,5'b00010,5'b00100,5'b01000,5'b10000,5'b11111};
                "0": font5x7 = {5'b01110,5'b10001,5'b10011,5'b10101,5'b11001,5'b10001,5'b01110};
                "1": font5x7 = {5'b00100,5'b01100,5'b00100,5'b00100,5'b00100,5'b00100,5'b01110};
                "2": font5x7 = {5'b01110,5'b10001,5'b00001,5'b00010,5'b00100,5'b01000,5'b11111};
                "3": font5x7 = {5'b11110,5'b00001,5'b00001,5'b01110,5'b00001,5'b00001,5'b11110};
                "4": font5x7 = {5'b00010,5'b00110,5'b01010,5'b10010,5'b11111,5'b00010,5'b00010};
                "5": font5x7 = {5'b11111,5'b10000,5'b10000,5'b11110,5'b00001,5'b00001,5'b11110};
                "6": font5x7 = {5'b01110,5'b10000,5'b10000,5'b11110,5'b10001,5'b10001,5'b01110};
                "7": font5x7 = {5'b11111,5'b00001,5'b00010,5'b00100,5'b01000,5'b01000,5'b01000};
                "8": font5x7 = {5'b01110,5'b10001,5'b10001,5'b01110,5'b10001,5'b10001,5'b01110};
                "9": font5x7 = {5'b01110,5'b10001,5'b10001,5'b01111,5'b00001,5'b00001,5'b01110};
                "+": font5x7 = {5'b00000,5'b00100,5'b00100,5'b11111,5'b00100,5'b00100,5'b00000};
                "=": font5x7 = {5'b00000,5'b11111,5'b00000,5'b11111,5'b00000,5'b00000,5'b00000};
                ":": font5x7 = {5'b00000,5'b00100,5'b00100,5'b00000,5'b00100,5'b00100,5'b00000};
                "-": font5x7 = {5'b00000,5'b00000,5'b00000,5'b11111,5'b00000,5'b00000,5'b00000};
                default: font5x7 = '0;
            endcase
        end
    endfunction

    initial begin
        for (i = 0; i < IMEM_DEPTH; i = i + 1) imem[i] = 32'h0000_0013;
        $readmemh(FIRMWARE, imem);

        // In this Harvard implementation, constants/.data are also readable
        // through the data port, so initialize the data-side image as well.
        for (i = 0; i < DMEM_DEPTH; i = i + 1) dmem[i] = 32'h0000_0000;
        $readmemh(FIRMWARE, dmem);
    end

    assign pc_word        = pc[31:2];
    assign dmem_word      = daddr[31:2];
    assign life_index     = (daddr - LIFE_BASE) >> 2;
    assign text_word_index = (daddr - VIDEO_TEXT_BASE) >> 2;
    assign text_char_base = {text_word_index, 2'b00};
    assign life_addr_valid = (daddr >= LIFE_BASE) && (daddr < (LIFE_BASE + LIFE_BYTES));
    assign text_addr_valid = (daddr >= VIDEO_TEXT_BASE) &&
                             (daddr < (VIDEO_TEXT_BASE + 32'd32));

    NEND_cpu_core u_cpu (
        .clk_i(clk_i), .rst_ni(rst_ni), .pc_o(pc), .pc_next_o(), .instr_i(instr),
        .dmem_re_o(dre), .dmem_we_o(dwe), .dmem_addr_o(daddr), .dmem_wdata_o(dwdata),
        .dmem_rdata_i(drdata), .irq_soft_i(1'b0),
        .irq_timer_i(mtime_q >= mtimecmp_q), .irq_ext_i(btn_pending_q), .ebreak_o(ebreak)
    );

    assign instr = (pc_word < IMEM_DEPTH)
                 ? imem[pc_word[IMEM_AW-1:0]] : 32'h0000_0013;

    always_comb begin
        drdata = 32'h0000_0000;
        if (daddr < DMEM_BYTES) begin
            drdata = dmem[dmem_word[DMEM_AW-1:0]];
        end else if (life_addr_valid) begin
            drdata = {31'b0, life_cells_q[life_index]};
        end else if (text_addr_valid) begin
            drdata = {
                video_text_q[text_char_base + 5'd3],
                video_text_q[text_char_base + 5'd2],
                video_text_q[text_char_base + 5'd1],
                video_text_q[text_char_base]
            };
        end else begin
            unique case (daddr)
                GPIO_IN:      drdata = {23'b0, btn_pending_q, buttons_i, switches_i};
                MTIME_LO:     drdata = mtime_q[31:0];
                MTIME_HI:     drdata = mtime_q[63:32];
                MTIMECMP_LO:  drdata = mtimecmp_q[31:0];
                MTIMECMP_HI:  drdata = mtimecmp_q[63:32];
                VIDEO_MODE:   drdata = {30'b0, video_mode_q};
                VIDEO_VAL0:   drdata = video_val0_q;
                VIDEO_VAL1:   drdata = video_val1_q;
                VIDEO_VAL2:   drdata = video_val2_q;
                default:      drdata = 32'h0000_0000;
            endcase
        end
    end

    // Keep dmem writes in a reset-free clocked block so Vivado infers
    // distributed RAM (LUTRAM) instead of 65,536 flip-flops.
    always_ff @(posedge clk_i) begin
        if ((|dwe) && (daddr < DMEM_BYTES)) begin
            if (dwe[0]) dmem[dmem_word[DMEM_AW-1:0]][7:0]   <= dwdata[7:0];
            if (dwe[1]) dmem[dmem_word[DMEM_AW-1:0]][15:8]  <= dwdata[15:8];
            if (dwe[2]) dmem[dmem_word[DMEM_AW-1:0]][23:16] <= dwdata[23:16];
            if (dwe[3]) dmem[dmem_word[DMEM_AW-1:0]][31:24] <= dwdata[31:24];
        end
    end

    always_ff @(posedge clk_i or negedge rst_ni) begin
        if (!rst_ni) begin
            btn_meta_q          <= 1'b0;
            btn_sync_q          <= 1'b0;
            btn_debounced_q     <= 1'b0;
            btn_debounced_last_q<= 1'b0;
            btn_debounce_count_q<= '0;
            btn_pending_q       <= 1'b0;
            mtime_q             <= 64'd0;
            mtimecmp_q          <= 64'hFFFF_FFFF_FFFF_FFFF;
            video_mode_q        <= 2'd0;
            video_val0_q        <= 32'd0;
            video_val1_q        <= 32'd0;
            video_val2_q        <= 32'd0;
            life_cells_q        <= '0;
            for (int j = 0; j < 32; j = j + 1) video_text_q[j] <= 8'h20;
        end else begin
            // Two-flop synchronizer followed by a stable-level debounce filter.
            btn_meta_q <= buttons_i[1];
            btn_sync_q <= btn_meta_q;
            btn_debounced_last_q <= btn_debounced_q;
            if (btn_sync_q == btn_debounced_q) begin
                btn_debounce_count_q <= '0;
            end else if (btn_debounce_count_q == BUTTON_DEBOUNCE_CYCLES - 1) begin
                btn_debounced_q <= btn_sync_q;
                btn_debounce_count_q <= '0;
            end else begin
                btn_debounce_count_q <= btn_debounce_count_q + 1'b1;
            end

            mtime_q <= mtime_q + 64'd1;

            if ((|dwe) && life_addr_valid && dwe[0])
                life_cells_q[life_index] <= dwdata[0];

            if ((|dwe) && (daddr == IRQ_ACK))       btn_pending_q <= 1'b0;
            if ((|dwe) && (daddr == MTIMECMP_LO))   mtimecmp_q[31:0]  <= dwdata;
            if ((|dwe) && (daddr == MTIMECMP_HI))   mtimecmp_q[63:32] <= dwdata;
            if ((|dwe) && (daddr == VIDEO_MODE))   video_mode_q <= dwdata[1:0];
            if ((|dwe) && (daddr == VIDEO_VAL0))   video_val0_q <= dwdata;
            if ((|dwe) && (daddr == VIDEO_VAL1))   video_val1_q <= dwdata;
            if ((|dwe) && (daddr == VIDEO_VAL2))   video_val2_q <= dwdata;

            if ((|dwe) && text_addr_valid) begin
                if (dwe[0]) video_text_q[text_char_base]       <= dwdata[7:0];
                if (dwe[1]) video_text_q[text_char_base + 5'd1] <= dwdata[15:8];
                if (dwe[2]) video_text_q[text_char_base + 5'd2] <= dwdata[23:16];
                if (dwe[3]) video_text_q[text_char_base + 5'd3] <= dwdata[31:24];
            end

            // The event is set after the acknowledgement test, so a new press
            // on the same clock as an ACK cannot be lost.
            if (btn_debounced_q && !btn_debounced_last_q)
                btn_pending_q <= 1'b1;
        end
    end

    logic [9:0] vga_x, vga_y;
    logic       vga_active;

    vga_timing u_vga (
        .clk_i(clk_i), .rst_ni(rst_ni), .x_o(vga_x), .y_o(vga_y), .active_o(vga_active),
        .hsync_o(vga_hs_o), .vsync_o(vga_vs_o)
    );

    assign x      = USE_EXT_VIDEO_XY ? ext_x_i      : vga_x;
    assign y      = USE_EXT_VIDEO_XY ? ext_y_i      : vga_y;
    assign active = USE_EXT_VIDEO_XY ? ext_active_i : vga_active;

    // Decode a 32-character status line. Each 5x7 glyph is enlarged 2x.
    always_comb begin
        text_region = (x >= 10'd16) && (x < 10'd400) &&
                      (y >= 10'd16) && (y < 10'd32);
        text_pixel = 1'b0;
        text_index = 0;
        text_col = 0;
        text_row = 0;
        text_glyph = '0;
        text_row_bits = '0;
        if (text_region) begin
            text_index = (x - 10'd16) / 12;
            text_col = ((x - 10'd16) % 12) / 2;
            text_row = (y - 10'd16) / 2;
            text_glyph = font5x7(video_text_q[text_index]);
            if ((text_row < 7) && (text_col < 5)) begin
                text_row_bits = text_glyph >> ((6 - text_row) * 5);
                text_pixel = text_row_bits[4 - text_col];
            end
        end
    end

    always_comb begin
        bar0_top = (video_val0_q[9:0] > 10'd300)
                 ? 10'd120 : (10'd420 - video_val0_q[9:0]);
        bar1_top = (video_val1_q[9:0] > 10'd300)
                 ? 10'd120 : (10'd420 - video_val1_q[9:0]);
        bar2_top = (video_val2_q[9:0] > 10'd300)
                 ? 10'd120 : (10'd420 - video_val2_q[9:0]);

        red = '0;
        green = '0;
        blue = '0;

        if (active) begin
            unique case (video_mode_q)
                2'd0: begin
                    // 40x30 Life grid: 14x14 pixels/cell, centered below its
                    // generation header so the text overlay does not cover cells.
                    red = 5'h00; green = 6'h02; blue = 5'h06;
                    if ((x >= 10'd40) && (x < 10'd600) &&
                        (y >= 10'd48) && (y < 10'd468)) begin
                        if (life_cells_q[((y - 10'd48) / 14) * LIFE_W +
                                         ((x - 10'd40) / 14)]) begin
                            red = 5'h1F; green = 6'h3F; blue = 5'h1F;
                        end else begin
                            red = 5'h01; green = 6'h03; blue = 5'h05;
                        end
                        if ((((x - 10'd40) % 14) == 0) ||
                            (((y - 10'd48) % 14) == 0)) begin
                            red = 5'h00; green = 6'h08; blue = 5'h10;
                        end
                    end
                end

                2'd1: begin
                    // Integer-program result: x, y and objective bars.
                    blue = 5'h05;
                    if ((y >= 10'd120) && (y < 10'd420)) begin
                        if ((x >= 10'd80) && (x < 10'd220) && (y >= bar0_top)) begin
                            green = 6'h3F;
                        end else if ((x >= 10'd270) && (x < 10'd410) && (y >= bar1_top)) begin
                            red = 5'h1F;
                        end else if ((x >= 10'd460) && (x < 10'd600) && (y >= bar2_top)) begin
                            red = 5'h1F; green = 6'h30;
                        end
                    end
                    if (y == 10'd420) begin red = 5'h1F; green = 6'h3F; blue = 5'h1F; end
                end

                2'd2: begin
                    // PI process controller: temperature, setpoint and output.
                    blue = 5'h04;
                    if ((y >= 10'd120) && (y < 10'd420)) begin
                        if ((x >= 10'd80) && (x < 10'd220) && (y >= bar0_top)) begin
                            green = 6'h3F;
                        end else if ((x >= 10'd270) && (x < 10'd410) && (y >= bar1_top)) begin
                            red = 5'h1F; green = 6'h30;
                        end else if ((x >= 10'd460) && (x < 10'd600) && (y >= bar2_top)) begin
                            red = 5'h1F;
                        end
                    end
                    if (y == 10'd420) begin red = 5'h1F; green = 6'h3F; blue = 5'h1F; end
                end

                default: begin
                    blue = 5'h04;
                end
            endcase

            // Overlay the text status line on the active application display.
            if (text_region && text_pixel) begin
                red = 5'h1F;
                green = 6'h3F;
                blue = 5'h1F;
            end
        end
    end

    assign vga_r_o = red;
    assign vga_g_o = green;
    assign vga_b_o = blue;
    assign leds_o  = {ebreak, btn_pending_q, video_mode_q};
endmodule
