`timescale 1ns/1ps

import cpu_sv_package::*;

module ctrl (
    input  opcode_e    opcode_i,
    input  logic [2:0] funct3_i,
    input  logic [6:0] funct7_i,

    output logic       is_cond_branch_o, // Used in bcu
    output logic       is_jal_o,
    output logic       is_jalr_o,
    output sel_alu_a_e alu_src1_ctrl_o,  // OP_A_PC, OP_A_RS1, OP_A_ZERO
    output sel_alu_b_e alu_src2_ctrl_o,  // OP_B_RS2, OP_B_IMM
    output alu_op_e    alu_ctrl_o,       // ALU_ADD, ALU_SUB, etc.
    output logic       datamem_re_o,
    output logic       datamem_we_o,
    output wb_sel_e    dataMem2Reg_o,    // SEL_ALU, SEL_LAU, SEL_PC4
    output logic       regfile_we_o
);

    always_comb begin
        // --- Hardware Defaults (Safe NOP State) ---
        is_cond_branch_o = 1'b0;
        is_jal_o         = 1'b0;
        is_jalr_o        = 1'b0;
        alu_src1_ctrl_o  = OP_A_RS1;
        alu_src2_ctrl_o  = OP_B_RS2;
        alu_ctrl_o       = ALU_ADD;
        datamem_re_o     = 1'b0;
        datamem_we_o     = 1'b0;
        dataMem2Reg_o    = SEL_ALU;
        regfile_we_o     = 1'b0;

        // --- Instruction Decoding Logic ---
        unique case (opcode_i)
            OPCODE_R_TYPE: begin
                regfile_we_o = 1'b1;
                unique case (funct3_i)
                    3'b000: alu_ctrl_o = (funct7_i == 7'b0100000) ? ALU_SUB : ALU_ADD;
                    3'b001: alu_ctrl_o = ALU_SLL;
                    3'b010: alu_ctrl_o = ALU_SLT;
                    3'b011: alu_ctrl_o = ALU_SLTU;
                    3'b100: alu_ctrl_o = ALU_XOR;
                    3'b101: alu_ctrl_o = (funct7_i == 7'b0100000) ? ALU_SRA : ALU_SRL;
                    3'b110: alu_ctrl_o = ALU_OR;
                    3'b111: alu_ctrl_o = ALU_AND;
                endcase
            end

            OPCODE_I_TYPE_ALU: begin
                regfile_we_o    = 1'b1;
                alu_src2_ctrl_o = OP_B_IMM;
                unique case (funct3_i)
                    3'b000: alu_ctrl_o = ALU_ADD;  // ADDI
                    3'b001: alu_ctrl_o = ALU_SLL;  // SLLI
                    3'b010: alu_ctrl_o = ALU_SLT;  // SLTI
                    3'b011: alu_ctrl_o = ALU_SLTU; // SLTIU
                    3'b100: alu_ctrl_o = ALU_XOR;  // XORI
                    3'b101: alu_ctrl_o = (funct7_i == 7'b0100000) ? ALU_SRA : ALU_SRL; // SRAI : SRLI
                    3'b110: alu_ctrl_o = ALU_OR;   // ORI
                    3'b111: alu_ctrl_o = ALU_AND;  // ANDI
                endcase
            end

            OPCODE_I_TYPE_LOAD: begin
                regfile_we_o    = 1'b1;
                alu_src2_ctrl_o = OP_B_IMM;
                datamem_re_o    = 1'b1;
                dataMem2Reg_o   = SEL_LAU;
            end

            OPCODE_S_TYPE: begin
                alu_src2_ctrl_o = OP_B_IMM;
                datamem_we_o    = 1'b1;
            end

            OPCODE_B_TYPE: begin
                is_cond_branch_o = 1'b1;
                alu_ctrl_o       = ALU_SUB;
            end

            OPCODE_U_TYPE_LUI: begin
                regfile_we_o    = 1'b1;
                alu_src1_ctrl_o = OP_A_ZERO;
                alu_src2_ctrl_o = OP_B_IMM;
            end

            OPCODE_U_TYPE_AUIPC: begin
                regfile_we_o    = 1'b1;
                alu_src1_ctrl_o = OP_A_PC;
                alu_src2_ctrl_o = OP_B_IMM;
            end

            OPCODE_I_TYPE_JALR: begin
                is_jalr_o       = 1'b1;
                regfile_we_o    = 1'b1;
                alu_src1_ctrl_o = OP_A_RS1;
                alu_src2_ctrl_o = OP_B_IMM;
                alu_ctrl_o      = ALU_ADD;
                dataMem2Reg_o   = SEL_PC4;
            end

            OPCODE_J_TYPE: begin
                is_jal_o      = 1'b1;
                regfile_we_o  = 1'b1;
                dataMem2Reg_o = SEL_PC4;
            end

            default: begin
                // Retain safe NOP defaults
            end
        endcase
    end

endmodule