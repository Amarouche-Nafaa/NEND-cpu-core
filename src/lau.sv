`timescale 1ns/1ps

module lau (
    input  logic        mem_re_i,          // Master Read Enable from Control Unit (1-bit)
    input  logic [31:0] mem_data_i,        // Raw 32-bit word from Data Memory
    input  logic        adrs_1_i,          // ALU result bit 1
    input  logic        adrs_0_i,          // ALU result bit 0
    input  logic [2:0]  f3_i,              // funct3 to decode lb/lh/lw/lbu/lhu

    output logic [31:0] aligned_data_o,    // Aligned & sign/zero-extended load data
    output logic        load_misaligned_o  // 1 if load address is misaligned (mcause = 4)
);

    // Internal wires matching your schematic nodes
    logic [31:0] stage1_mux_out;
    logic [31:0] stage2_mux_out;
    logic        raw_misaligned;

    // =========================================================================
    // 1. DATA PATH: The Cascaded Right-Shift Multiplexers
    // =========================================================================
    assign stage1_mux_out = adrs_1_i ? (mem_data_i >> 16) : mem_data_i;
    assign stage2_mux_out = adrs_0_i ? (stage1_mux_out >> 8) : stage1_mux_out;

    // --- Icarus Bug Fix: Extract physical data slices and sign bits ---
    wire [7:0]  s2_byte      = stage2_mux_out[7:0];
    wire        s2_byte_sign = stage2_mux_out[7];
    wire [15:0] s2_hw        = stage2_mux_out[15:0];
    wire        s2_hw_sign   = stage2_mux_out[15];

    // =========================================================================
    // 2. MASK UNIT, SIGN EXTENSION (SE) & ALIGNMENT CHECK
    // =========================================================================
    always_comb begin
        // Hardware defaults to prevent inferred latches
        aligned_data_o = '0;
        raw_misaligned = 1'b0;

        unique case (f3_i)
            // lb (Load Byte - Signed) - never misaligned
            3'b000: begin
                aligned_data_o = { {24{s2_byte_sign}}, s2_byte };
                raw_misaligned = 1'b0;
            end

            // lh (Load Halfword - Signed) - misaligned if bit 0 is 1
            3'b001: begin
                aligned_data_o = { {16{s2_hw_sign}}, s2_hw };
                raw_misaligned = adrs_0_i;
            end

            // lw (Load Word) - bypasses shifter muxes; misaligned if bit 1 or 0 is 1
            3'b010: begin
                aligned_data_o = mem_data_i;
                raw_misaligned = adrs_1_i | adrs_0_i;
            end

            // lbu (Load Byte - Unsigned) - never misaligned
            3'b100: begin
                aligned_data_o = { 24'b0, s2_byte };
                raw_misaligned = 1'b0;
            end

            // lhu (Load Halfword - Unsigned) - misaligned if bit 0 is 1
            3'b101: begin
                aligned_data_o = { 16'b0, s2_hw };
                raw_misaligned = adrs_0_i;
            end

            default: begin
                aligned_data_o = '0;
                raw_misaligned = 1'b0;
            end
        endcase
    end

    // Gate exception flag with mem_re_i so non-load instructions never fault
    assign load_misaligned_o = mem_re_i & raw_misaligned;

endmodule