`timescale 1ns/1ps

module NEND_c_sim_tb;
    import cpu_sv_package::*;

    // =========================================================================
    // 1. MEMORY & MMIO ADDRESS MAP (Matches sw/com/link.ld & sw/com/NEND.h)
    // =========================================================================
    localparam int          RAM_WORDS          = 16384;          // 64 KiB
    localparam logic [31:0] RAM_BYTES          = 32'h0001_0000;

    localparam logic [31:0] MMIO_EXIT_ADDR     = 32'h8000_0000;
    localparam logic [31:0] MMIO_PUTC_ADDR     = 32'h8000_0004;
    localparam logic [31:0] MMIO_MTIME_LO      = 32'h8000_0008;
    localparam logic [31:0] MMIO_MTIME_HI      = 32'h8000_000C;
    localparam logic [31:0] MMIO_MTIMECMP_LO   = 32'h8000_0010;
    localparam logic [31:0] MMIO_MTIMECMP_HI   = 32'h8000_0014;
    localparam logic [31:0] MMIO_IRQ_EXT_ADDR  = 32'h8000_0018;
    localparam logic [31:0] MMIO_IRQ_SOFT_ADDR = 32'h8000_001C;

    // =========================================================================
    // 2. CORE SIGNALS & INSTANTIATION
    // =========================================================================
    logic        clk_i;
    logic        rst_ni;
    logic [31:0] pc;
    logic [31:0] instr;
    logic        dmem_re;
    logic [3:0]  dmem_we;
    logic [31:0] dmem_addr;
    logic [31:0] dmem_wdata;
    logic [31:0] dmem_rdata;
    logic        irq_soft;
    logic        irq_timer;
    logic        irq_ext;
    logic        ebreak;

    NEND_cpu_core #(
        .RESET_ADDR  (32'h0000_0000),
        .RESET_MTVEC (32'h0000_0000),
        .HART_ID     (32'h0000_0000)
    ) u_cpu_core (
        .clk_i        (clk_i),
        .rst_ni       (rst_ni),
        .pc_o         (pc),
        .instr_i      (instr),
        .dmem_re_o    (dmem_re),
        .dmem_we_o    (dmem_we),
        .dmem_addr_o  (dmem_addr),
        .dmem_wdata_o (dmem_wdata),
        .dmem_rdata_i (dmem_rdata),
        .irq_soft_i   (irq_soft),
        .irq_timer_i  (irq_timer),
        .irq_ext_i    (irq_ext),
        .ebreak_o     (ebreak)
    );

    // =========================================================================
    // 3. UNIFIED 64 KB DUAL-PORT SIMULATION RAM + MMIO PERIPHERALS
    // =========================================================================
    logic [31:0] ram [0:RAM_WORDS-1];
    logic [63:0] mtime_q;
    logic [63:0] mtimecmp_q;
    logic        irq_ext_q;
    logic        irq_soft_q;
    int          cycle_cnt;
    int          max_cycles;

    logic        is_ram_addr;
    logic [13:0] pc_word_idx;
    logic [13:0] ram_word_idx;
    logic [31:0] mtime_lo, mtime_hi, mtimecmp_lo, mtimecmp_hi;

    assign is_ram_addr  = (dmem_addr < RAM_BYTES);
    assign pc_word_idx  = pc[15:2];
    assign ram_word_idx = dmem_addr[15:2];

    assign mtime_lo     = mtime_q[31:0];
    assign mtime_hi     = mtime_q[63:32];
    assign mtimecmp_lo  = mtimecmp_q[31:0];
    assign mtimecmp_hi  = mtimecmp_q[63:32];

    assign irq_timer    = (mtime_q >= mtimecmp_q);
    assign irq_ext      = irq_ext_q;
    assign irq_soft     = irq_soft_q;

    // Combinational Instruction Fetch (Port A)
    assign instr = (pc < RAM_BYTES) ? ram[pc_word_idx] : 32'h0000_0013;

    // Combinational Data / MMIO Read (Port B)
    always_comb begin
        if (is_ram_addr) begin
            dmem_rdata = ram[ram_word_idx];
        end else begin
            case (dmem_addr)
                MMIO_MTIME_LO:      dmem_rdata = mtime_lo;
                MMIO_MTIME_HI:      dmem_rdata = mtime_hi;
                MMIO_MTIMECMP_LO:   dmem_rdata = mtimecmp_lo;
                MMIO_MTIMECMP_HI:   dmem_rdata = mtimecmp_hi;
                MMIO_IRQ_EXT_ADDR:  dmem_rdata = {31'b0, irq_ext_q};
                MMIO_IRQ_SOFT_ADDR: dmem_rdata = {31'b0, irq_soft_q};
                default:            dmem_rdata = 32'h0000_0000;
            endcase
        end
    end

    // Synchronous RAM Writes, MMIO Devices & Cycle Watchdog
    always_ff @(posedge clk_i or negedge rst_ni) begin
        if (!rst_ni) begin
            mtime_q    <= 64'd0;
            mtimecmp_q <= 64'hFFFF_FFFF_FFFF_FFFF;
            irq_ext_q  <= 1'b0;
            irq_soft_q <= 1'b0;
            cycle_cnt  <= 0;
        end else begin
            mtime_q   <= mtime_q + 64'd1;
            cycle_cnt <= cycle_cnt + 1;

            if (is_ram_addr) begin
                if (dmem_we[0]) ram[ram_word_idx][7:0]   <= dmem_wdata[7:0];
                if (dmem_we[1]) ram[ram_word_idx][15:8]  <= dmem_wdata[15:8];
                if (dmem_we[2]) ram[ram_word_idx][23:16] <= dmem_wdata[23:16];
                if (dmem_we[3]) ram[ram_word_idx][31:24] <= dmem_wdata[31:24];
            end else if (|dmem_we) begin
                case (dmem_addr)
                    MMIO_EXIT_ADDR: begin
                        $display("");
                        if (dmem_wdata == 32'd0) begin
                            $display("=====================================================================");
                            $display("  C SIM PASS (exit code = 0, cycles = %0d)", cycle_cnt);
                            $display("=====================================================================");
                            $finish;
                        end else begin
                            $display("=====================================================================");
                            $display("  C SIM FAIL (exit code = %0d / 0x%08h, cycles = %0d)",
                                     dmem_wdata, dmem_wdata, cycle_cnt);
                            $display("=====================================================================");
                            $fatal(1);
                        end
                    end

                    MMIO_PUTC_ADDR: begin
                        $write("%c", dmem_wdata[7:0]);
                        $fflush();
                    end

                    MMIO_MTIMECMP_LO:   mtimecmp_q[31:0]  <= dmem_wdata;
                    MMIO_MTIMECMP_HI:   mtimecmp_q[63:32] <= dmem_wdata;
                    MMIO_IRQ_EXT_ADDR:  irq_ext_q         <= dmem_wdata[0];
                    MMIO_IRQ_SOFT_ADDR: irq_soft_q        <= dmem_wdata[0];
                    default: ;
                endcase
            end

            if (cycle_cnt >= max_cycles) begin
                $display("");
                $display("=====================================================================");
                $display("  C SIM TIMEOUT after %0d cycles (PC = 0x%08h)", cycle_cnt, pc);
                $display("=====================================================================");
                $fatal(1);
            end
        end
    end

    // =========================================================================
    // 4. CLOCK GENERATOR & SIMULATION STARTUP
    // =========================================================================
    initial clk_i = 1'b0;
    always #5 clk_i = ~clk_i;

    initial begin
        string hex_file;
        int    dump_waves;
        int    i;

        max_cycles = 2000000;
        void'($value$plusargs("MAX_CYCLES=%d", max_cycles));

        dump_waves = 0;
        void'($value$plusargs("WAVES=%d", dump_waves));
        if (dump_waves != 0) begin
            $dumpfile("build/NEND_c_sim_waves.vcd");
            $dumpvars(0, NEND_c_sim_tb);
        end

        for (i = 0; i < RAM_WORDS; i = i + 1) begin
            ram[i] = 32'h0000_0000;
        end

        if (!$value$plusargs("HEX=%s", hex_file)) begin
            $display("[ERROR] Missing +HEX=<path> argument.");
            $fatal(1);
        end
        $readmemh(hex_file, ram);

        rst_ni = 1'b0;
        repeat (2) @(negedge clk_i);
        rst_ni = 1'b1;
    end

endmodule