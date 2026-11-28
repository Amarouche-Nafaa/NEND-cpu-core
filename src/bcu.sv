`timescale 1ns/1ps
import cpu_sv_package::*;

module bcu (
    input  logic [2:0] f3_i,
    input  logic [3:0] flags_i,          // Unpacked inside as {Z, S, O, C}
    input  logic       is_cond_branch_i, // 1 if the instruction is a conditional branch
    input  logic       is_jal_i,
    input  logic       is_jalr_i,

    output pc_src_e    pc_src_o          // PC_PLUS_4, PC_TARGET, PC_ALU
);

    // Internal wires
    logic z, s, o, c;
    logic take_branch;

    // Unpack the flags bus for readability
    assign {z, s, o, c} = flags_i;

    // =========================================================================
    // 1. Evaluate Conditional Branch Logic (The Comparator Cloud)
    // =========================================================================
    always_comb begin
        take_branch = 1'b0;

        if (is_cond_branch_i) begin
            unique case (f3_i)
                F3_BEQ:  take_branch = (z == 1'b1);
                F3_BNE:  take_branch = (z == 1'b0);
                F3_BLT:  take_branch = (s != o);
                F3_BGE:  take_branch = (s == o);
                F3_BLTU: take_branch = (c == 1'b0);
                F3_BGEU: take_branch = (c == 1'b1);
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