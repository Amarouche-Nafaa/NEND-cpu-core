`timescale 1ns/1ps

module lau
    import cpu_sv_package::*;
(
    input  logic        mem_re_i,          // Master Read Enable from Control Unit (1-bit)
    input  logic [31:0] mem_data_i,        // Raw 32-bit word from Data Memory
    input  logic        adrs_1_i,          // ALU result bit 1
    input  logic        adrs_0_i,          // ALU result bit 0
    input  logic [2:0]  f3_i,              // funct3 to decode lb/lh/lw/lbu/lhu

    output logic [31:0] aligned_data_o,    // Aligned & sign/zero-extended load data
    output logic        load_misaligned_o  // 1 if load address is misaligned (mcause = 4)
);

    logic [15:0] halfword_sel;
    logic [7:0]  byte_sel;
    logic        hw_sign;
    logic        byte_sign;
    logic        raw_misaligned;

    // =========================================================================
    // 1. DATA PATH: Narrowed Halfword & Byte Selection Muxes
    // =========================================================================
    assign halfword_sel = adrs_1_i ? mem_data_i[31:16] : mem_data_i[15:0];
    assign byte_sel     = adrs_0_i ? halfword_sel[15:8] : halfword_sel[7:0];
    assign hw_sign      = halfword_sel[15];
    assign byte_sign    = byte_sel[7];

    // =========================================================================
    // 2. SIGN/ZERO EXTENSION & ALIGNMENT CHECK
    // =========================================================================
    always_comb begin
        aligned_data_o = '0;
        raw_misaligned = 1'b0;

        unique case (f3_i)
            F3_LB: begin
                aligned_data_o = { {24{byte_sign}}, byte_sel };
            end

            F3_LH: begin
                aligned_data_o = { {16{hw_sign}}, halfword_sel };
                raw_misaligned = adrs_0_i;
            end

            F3_LW: begin
                aligned_data_o = mem_data_i;
                raw_misaligned = adrs_1_i | adrs_0_i;
            end

            F3_LBU: begin
                aligned_data_o = { 24'b0, byte_sel };
            end

            F3_LHU: begin
                aligned_data_o = { 16'b0, halfword_sel };
                raw_misaligned = adrs_0_i;
            end

            default: begin
                // Retain safe zero defaults
            end
        endcase
    end

    // Gate exception flag with mem_re_i so non-load instructions never fault
    assign load_misaligned_o = mem_re_i & raw_misaligned;

endmodule
