`timescale 1ns/1ps

module instr_mem_wrapper #(
    parameter int          DEPTH        = 1024,
    parameter              INIT_FILE    = "firmware.hex",
    parameter logic [31:0] RESET_VECTOR = 32'h0000_0000
)(
    input  logic        clk_i,
    input  logic        rst_ni,
    input  logic [31:0] pc_i,
    input  logic [31:0] pc_next_i,
    output logic [31:0] instr_o
);

`ifdef USE_OPENRAM

    logic csb0;
    assign csb0 = 1'b0;

    sram_4kb_32b_openram_rom u_physical_macro (
        .clk0   (clk_i),
        .csb0   (csb0),
        .addr0  (pc_i[11:2]),
        .dout0  (instr_o)
    );

`elsif FPGA_BRAM

    localparam int ADDR_BITS = $clog2(DEPTH);
    localparam logic [29:0] DEPTH_WORDS = DEPTH;
    (* ram_style = "block" *) logic [31:0] bram [0:DEPTH-1];

    logic [31:0] fetch_pc;
    logic [29:0] fetch_word_addr;
    logic        fetch_in_range;

    assign fetch_pc        = (!rst_ni) ? RESET_VECTOR : pc_next_i;
    assign fetch_word_addr = fetch_pc[31:2];
    assign fetch_in_range  = (fetch_word_addr < DEPTH_WORDS);

    initial begin
        for (int i = 0; i < DEPTH; i++) bram[i] = 32'h0000_0013;
        $readmemh(INIT_FILE, bram);
    end

    // Fetch the address that the PC will take on this clock edge.  This keeps
    // the synchronous BRAM output aligned with the CPU's single-cycle PC.
    always_ff @(posedge clk_i) begin
        if (fetch_in_range) begin
            instr_o <= bram[fetch_word_addr[ADDR_BITS-1:0]];
        end else begin
            instr_o <= 32'h0000_0013; // NOP, matching instr_mem_behavioral
        end
    end

`else

    instr_mem_behavioral #(
        .DEPTH     (DEPTH),
        .INIT_FILE (INIT_FILE)
    ) u_behav_macro (
        .pc_i    (pc_i),
        .instr_o (instr_o)
    );

`endif

endmodule
