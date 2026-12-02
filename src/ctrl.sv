`timescale 1ns/1ps

module ctrl
    import cpu_sv_package::*;
(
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
    output logic       regfile_we_o,
    output logic       illegal_instr_o   // 1 if instruction encoding is illegal (mcause = 2)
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
        illegal_instr_o  = 1'b0;

        // --- Instruction Decoding Logic ---
        unique case (opcode_i)
            OPCODE_R_TYPE: begin
                unique case (funct3_i)
                    3'b000: begin
                        if (funct7_i == 7'b0000000) begin
                            alu_ctrl_o   = ALU_ADD;
                            regfile_we_o = 1'b1;
                        end else if (funct7_i == 7'b0100000) begin
                            alu_ctrl_o   = ALU_SUB;
                            regfile_we_o = 1'b1;
                        end else begin
                            illegal_instr_o = 1'b1;
                        end
                    end
                    3'b001: begin
                        if (funct7_i == 7'b0000000) begin
                            alu_ctrl_o   = ALU_SLL;
                            regfile_we_o = 1'b1;
                        end else begin
                            illegal_instr_o = 1'b1;
                        end
                    end
                    3'b010: begin
                        if (funct7_i == 7'b0000000) begin
                            alu_ctrl_o   = ALU_SLT;
                            regfile_we_o = 1'b1;
                        end else begin
                            illegal_instr_o = 1'b1;
                        end
                    end
                    3'b011: begin
                        if (funct7_i == 7'b0000000) begin
                            alu_ctrl_o   = ALU_SLTU;
                            regfile_we_o = 1'b1;
                        end else begin
                            illegal_instr_o = 1'b1;
                        end
                    end
                    3'b100: begin
                        if (funct7_i == 7'b0000000) begin
                            alu_ctrl_o   = ALU_XOR;
                            regfile_we_o = 1'b1;
                        end else begin
                            illegal_instr_o = 1'b1;
                        end
                    end
                    3'b101: begin
                        if (funct7_i == 7'b0000000) begin
                            alu_ctrl_o   = ALU_SRL;
                            regfile_we_o = 1'b1;
                        end else if (funct7_i == 7'b0100000) begin
                            alu_ctrl_o   = ALU_SRA;
                            regfile_we_o = 1'b1;
                        end else begin
                            illegal_instr_o = 1'b1;
                        end
                    end
                    3'b110: begin
                        if (funct7_i == 7'b0000000) begin
                            alu_ctrl_o   = ALU_OR;
                            regfile_we_o = 1'b1;
                        end else begin
                            illegal_instr_o = 1'b1;
                        end
                    end
                    3'b111: begin
                        if (funct7_i == 7'b0000000) begin
                            alu_ctrl_o   = ALU_AND;
                            regfile_we_o = 1'b1;
                        end else begin
                            illegal_instr_o = 1'b1;
                        end
                    end
                endcase
            end

            OPCODE_I_TYPE_ALU: begin
                alu_src2_ctrl_o = OP_B_IMM;
                unique case (funct3_i)
                    3'b000: begin // ADDI
                        alu_ctrl_o   = ALU_ADD;
                        regfile_we_o = 1'b1;
                    end
                    3'b001: begin // SLLI
                        if (funct7_i == 7'b0000000) begin
                            alu_ctrl_o   = ALU_SLL;
                            regfile_we_o = 1'b1;
                        end else begin
                            illegal_instr_o = 1'b1;
                        end
                    end
                    3'b010: begin // SLTI
                        alu_ctrl_o   = ALU_SLT;
                        regfile_we_o = 1'b1;
                    end
                    3'b011: begin // SLTIU
                        alu_ctrl_o   = ALU_SLTU;
                        regfile_we_o = 1'b1;
                    end
                    3'b100: begin // XORI
                        alu_ctrl_o   = ALU_XOR;
                        regfile_we_o = 1'b1;
                    end
                    3'b101: begin // SRLI / SRAI
                        if (funct7_i == 7'b0000000) begin
                            alu_ctrl_o   = ALU_SRL;
                            regfile_we_o = 1'b1;
                        end else if (funct7_i == 7'b0100000) begin
                            alu_ctrl_o   = ALU_SRA;
                            regfile_we_o = 1'b1;
                        end else begin
                            illegal_instr_o = 1'b1;
                        end
                    end
                    3'b110: begin // ORI
                        alu_ctrl_o   = ALU_OR;
                        regfile_we_o = 1'b1;
                    end
                    3'b111: begin // ANDI
                        alu_ctrl_o   = ALU_AND;
                        regfile_we_o = 1'b1;
                    end
                endcase
            end

            OPCODE_I_TYPE_LOAD: begin
                unique case (funct3_i)
                    F3_LB, F3_LH, F3_LW, F3_LBU, F3_LHU: begin
                        regfile_we_o    = 1'b1;
                        alu_src2_ctrl_o = OP_B_IMM;
                        datamem_re_o    = 1'b1;
                        dataMem2Reg_o   = SEL_LAU;
                    end
                    default: illegal_instr_o = 1'b1;
                endcase
            end

            OPCODE_S_TYPE: begin
                unique case (funct3_i)
                    F3_SB, F3_SH, F3_SW: begin
                        alu_src2_ctrl_o = OP_B_IMM;
                        datamem_we_o    = 1'b1;
                    end
                    default: illegal_instr_o = 1'b1;
                endcase
            end

            OPCODE_B_TYPE: begin
                unique case (funct3_i)
                    F3_BEQ, F3_BNE, F3_BLT, F3_BGE, F3_BLTU, F3_BGEU: begin
                        is_cond_branch_o = 1'b1;
                        alu_ctrl_o       = ALU_SUB;
                    end
                    default: illegal_instr_o = 1'b1;
                endcase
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
                if (funct3_i == 3'b000) begin
                    is_jalr_o       = 1'b1;
                    regfile_we_o    = 1'b1;
                    alu_src1_ctrl_o = OP_A_RS1;
                    alu_src2_ctrl_o = OP_B_IMM;
                    alu_ctrl_o      = ALU_ADD;
                    dataMem2Reg_o   = SEL_PC4;
                end else begin
                    illegal_instr_o = 1'b1;
                end
            end

            OPCODE_J_TYPE: begin
                is_jal_o      = 1'b1;
                regfile_we_o  = 1'b1;
                dataMem2Reg_o = SEL_PC4;
            end

            default: begin
                illegal_instr_o = 1'b1;
            end
        endcase
    end

endmodule