`timescale 1ns/1ps

module instr_mem_behavioral #(
    parameter int DEPTH     = 1024,
    parameter     INIT_FILE = "firmware.hex"
)(
    input  logic [31:0] pc_i,
    output logic [31:0] instr_o
);

    localparam int          ADDR_W    = $clog2(DEPTH);
    localparam logic [31:0] MAX_WORDS = DEPTH;

    // The physical memory array (Word addressed)
    logic [31:0] memory_array [0:DEPTH-1];

    // =========================================================================
    // X-State Scrubbing & Firmware Loading (Simulation Only)
    // =========================================================================
    // Pre-fill with RV32I NOP (addi x0, x0, 0) before loading firmware so
    // unused tail addresses never return X.
    integer i;
    initial begin
        for (i = 0; i < DEPTH; i = i + 1) begin
            memory_array[i] = 32'h0000_0013;
        end
        $readmemh(INIT_FILE, memory_array);
    end

    // =========================================================================
    // Asynchronous Combinational Fetch
    // =========================================================================
    logic [29:0]       word_addr;
    logic [ADDR_W-1:0] mem_idx;
    logic              in_bounds;

    assign word_addr = pc_i[31:2];
    assign mem_idx   = word_addr[ADDR_W-1:0];
    assign in_bounds = ({2'b00, word_addr} < MAX_WORDS);

    // Fetch instruction. If PC is out of bounds, return NOP (safe fallback)
    assign instr_o = in_bounds ? memory_array[mem_idx] : 32'h0000_0013;

endmodule
