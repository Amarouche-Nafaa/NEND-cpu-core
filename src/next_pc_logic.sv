`timescale 1ns/1ps

module next_pc_logic
    import cpu_sv_package::*;
(
    input  logic [31:0] pc_curr_i,          // Current PC value
    input  logic [31:0] pc_plus_4_i,        // PC + 4
    input  logic [31:0] imm_i,              // Immediate value
    input  logic [31:0] alu_res_i,          // ALU result
    input  pc_src_e     pc_src_i,           // Normal branch/jump selection

    // Trap & MRET Override Inputs
    input  logic        trap_taken_i,
    input  logic        is_mret_i,
    input  logic [31:0] trap_target_i,      // Direct or vectored mtvec target
    input  logic [31:0] mepc_i,             // Saved exception return PC

    output logic [31:0] pc_next_o,          // Final next PC to pc_reg
    output logic [31:0] normal_pc_next_o,   // Pre-trap target (for mtval on misaligned jump/branch)
    output logic        instr_misaligned_o  // 1 if taken branch/jump target is not 4-byte aligned
);

    logic [31:0] branch_target;
    logic [31:0] jalr_target;
    logic [31:0] normal_pc_next;

    // --- 1. Branch & JALR Targets ---
    assign branch_target = pc_curr_i + imm_i;
    assign jalr_target   = {alu_res_i[31:1], 1'b0};

    // --- 2. Pre-Trap Next PC Selection ---
    always_comb begin
        unique case (pc_src_i)
            PC_ALU:    normal_pc_next = jalr_target;
            PC_TARGET: normal_pc_next = branch_target;
            PC_PLUS_4: normal_pc_next = pc_plus_4_i;
            default:   normal_pc_next = pc_plus_4_i;
        endcase
    end

    assign normal_pc_next_o   = normal_pc_next;
    assign instr_misaligned_o = (pc_src_i != PC_PLUS_4) && (|normal_pc_next[1:0]);

    // --- 3. Post-Trap / MRET Priority Redirect ---
    always_comb begin
        if (trap_taken_i) begin
            pc_next_o = trap_target_i;
        end else if (is_mret_i) begin
            pc_next_o = mepc_i;
        end else begin
            pc_next_o = normal_pc_next;
        end
    end

endmodule
