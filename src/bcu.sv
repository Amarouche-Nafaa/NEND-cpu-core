`timescale 1ns/1ps

module bcu
    import cpu_sv_package::*;
(
    input  logic [2:0] f3_i,
    input  logic       z_i,
    input  logic       s_i,
    input  logic       ovfl_i,
    input  logic       carry_i,
    input  logic       is_cond_branch_i, // 1 if the instruction is a conditional branch
    input  logic       is_jal_i,
    input  logic       is_jalr_i,

    output pc_src_e    pc_src_o          // PC_PLUS_4, PC_TARGET, PC_ALU
);

    logic take_branch;

    // =========================================================================
    // 1. Evaluate Conditional Branch Logic (The Comparator Cloud)
    // =========================================================================
    always_comb begin
        take_branch = 1'b0;

        if (is_cond_branch_i) begin
            unique case (f3_i)
                F3_BEQ:  take_branch = z_i;
                F3_BNE:  take_branch = ~z_i;
                F3_BLT:  take_branch = (s_i != ovfl_i);
                F3_BGE:  take_branch = (s_i == ovfl_i);
                F3_BLTU: take_branch = ~carry_i;
                F3_BGEU: take_branch = carry_i;
                default: take_branch = 1'b0;
            endcase
        end
    end

    // =========================================================================
    // 2. Priority Encoder Logic (The Multiplexer Chain)
    // =========================================================================
    always_comb begin
        if (is_jalr_i) begin
            pc_src_o = PC_ALU;
        end else if (is_jal_i || take_branch) begin
            pc_src_o = PC_TARGET;
        end else begin
            pc_src_o = PC_PLUS_4;
        end
    end

endmodule
