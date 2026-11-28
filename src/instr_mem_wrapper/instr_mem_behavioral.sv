`timescale 1ns/1ps

module instr_mem_behavioral #(
    parameter int    DEPTH     = 1024,
    parameter string INIT_FILE = "firmware.hex"
)(
    input  logic [31:0] pc_i,
    output logic [31:0] instr_o
);

    localparam logic [29:0] MAX_WORDS = DEPTH;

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
    // Shift PC right by 2 to convert Byte-Address to Word-Address
    wire [29:0] word_addr = pc_i[31:2];

    // Fetch instruction. If PC is out of bounds, return NOP (safe fallback)
    assign instr_o = (word_addr < MAX_WORDS) ? memory_array[word_addr] : 32'h0000_0013;

endmodule