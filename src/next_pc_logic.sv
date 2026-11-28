`timescale 1ns/1ps
import cpu_sv_package::*;

module next_pc_logic (
    input  logic [31:0] pc_curr_i,   // Current PC value
    input  logic [31:0] pc_plus_4_i, // PC + 4
    input  logic [31:0] imm_i,       // Immediate value
    input  logic [31:0] alu_res_i,   // ALU result
    input  pc_src_e     pc_src_i,    // PC source selection

    output logic [31:0] pc_next_o
);

    // Internal wires
    logic [31:0] branch_target;
    logic [31:0] jalr_target;

    // --- Internal Hardware: Branch Target Adder ---
    assign branch_target = pc_curr_i + imm_i;

    // --- Internal Hardware: JALR LSB Masking ---
    assign jalr_target = alu_res_i & 32'hFFFFFFFE;

    // --- 3:1 Mux Selection Logic ---
    always_comb begin
        unique case (pc_src_i)
            PC_ALU:    pc_next_o = jalr_target;   // Jump to ALU result with LSB cleared (JALR)
            PC_TARGET: pc_next_o = branch_target; // Jump to branch/JAL target
            PC_PLUS_4: pc_next_o = pc_plus_4_i;   // Fall through to PC + 4
            default:   pc_next_o = pc_plus_4_i;   // Safe fallthrough
        endcase
    end

endmodule