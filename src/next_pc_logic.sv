`timescale 1ns/1ps

module next_pc_logic
    import cpu_sv_package::*;
(
    input  logic [31:0] pc_curr_i,          // Current PC value
    input  logic [31:0] pc_plus_4_i,        // PC + 4
    input  logic [31:0] imm_i,              // Immediate value
    input  logic [31:0] alu_res_i,          // ALU result
    input  pc_src_e     pc_src_i,           // PC source selection

    output logic [31:0] pc_next_o,
    output logic        instr_misaligned_o  // 1 if taken branch/jump target is not 4-byte aligned (mcause = 0)
);

    logic [31:0] branch_target;
    logic [31:0] jalr_target;

    // --- Internal Hardware: Branch Target Adder ---
    assign branch_target = pc_curr_i + imm_i;

    // --- Internal Hardware: JALR LSB Masking ---
    assign jalr_target = {alu_res_i[31:1], 1'b0};

    // --- 3:1 Mux Selection Logic ---
    always_comb begin
        unique case (pc_src_i)
            PC_ALU:    pc_next_o = jalr_target;   // Jump to ALU result with LSB cleared (JALR)
            PC_TARGET: pc_next_o = branch_target; // Jump to branch/JAL target
            PC_PLUS_4: pc_next_o = pc_plus_4_i;   // Fall through to PC + 4
            default:   pc_next_o = pc_plus_4_i;   // Safe fallthrough
        endcase
    end

    // Base RV32I (no C extension) requires 4-byte alignment on taken branches/jumps
    assign instr_misaligned_o = (pc_src_i != PC_PLUS_4) && (|pc_next_o[1:0]);

endmodule