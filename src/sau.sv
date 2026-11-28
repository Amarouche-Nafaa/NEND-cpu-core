`timescale 1ns/1ps
import cpu_sv_package::*;

module sau (
    input  logic        mem_we_i,           // Master Write Enable from Control Unit (1-bit)
    input  logic [31:0] rs2_val_i,          // Raw data to store
    input  logic        adrs_1_i,           // ALU result bit 1
    input  logic        adrs_0_i,           // ALU result bit 0
    input  logic [2:0]  f3_i,               // funct3 to decode sb/sh/sw

    output logic [31:0] wdata_o,            // Replicated data
    output logic [3:0]  strobe_o,           // 4-bit Write Strobe for the memory
    output logic        store_misaligned_o  // 1 if store address is misaligned
);

    logic [3:0] raw_strobe;     // 4-bit Write Strobe before gating with mem_we_i
    logic       raw_misaligned; // 1-bit flag for misaligned stores

    // --- Icarus Bug Fix: Extract physical data slices ---
    wire [7:0]  rs2_byte = rs2_val_i[7:0];
    wire [15:0] rs2_hw   = rs2_val_i[15:0];

    always_comb begin
        // Default assignments to prevent inferred latches
        wdata_o        = rs2_val_i;
        raw_strobe     = 4'b0000;
        raw_misaligned = 1'b0;

        unique case (f3_i)
            F3_SB: begin
                wdata_o        = {4{rs2_byte}};
                raw_strobe     = 4'b0001 << {adrs_1_i, adrs_0_i};
                raw_misaligned = 1'b0;
            end

            F3_SH: begin
                wdata_o        = {2{rs2_hw}};
                raw_strobe     = adrs_1_i ? 4'b1100 : 4'b0011;
                raw_misaligned = adrs_0_i;
            end

            F3_SW: begin
                wdata_o        = rs2_val_i;
                raw_strobe     = 4'b1111;
                raw_misaligned = adrs_1_i | adrs_0_i;
            end

            default: begin
                wdata_o        = rs2_val_i;
                raw_strobe     = 4'b0000;
                raw_misaligned = 1'b0;
            end
        endcase
    end

    // Gate both the exception flag and the memory strobe with mem_we_i
    assign store_misaligned_o = mem_we_i & raw_misaligned;
    assign strobe_o           = (mem_we_i & ~raw_misaligned) ? raw_strobe : 4'b0000;

endmodule