`timescale 1ns/1ps

import cpu_sv_package::*;


module decoder (
    input  logic [31:0] instr_i,

    // Wire Stripper Outputs
    output opcode_e     op_o,
    output logic [4:0]  rd_o,
    output logic [2:0]  f3_o,
    output logic [4:0]  rs1_o,
    output logic [4:0]  rs2_o,
    output logic [6:0]  f7_o,
    
    // Immediate Generation Output
    output logic [31:0] imm_o
);

    // --- 1. The Wire Stripper ---
    assign op_o  = opcode_e'(instr_i[6:0]); 
    assign rd_o  = instr_i[11:7];
    assign f3_o  = instr_i[14:12];
    assign rs1_o = instr_i[19:15];
    assign rs2_o = instr_i[24:20];
    assign f7_o  = instr_i[31:25];

    // --- Icarus Bug Fix: Pre-slice wires to enforce strict boundaries ---
    wire        i31     = instr_i[31];
    wire [11:0] i31_20  = instr_i[31:20];
    wire [6:0]  i31_25  = instr_i[31:25];
    wire [4:0]  i11_7   = instr_i[11:7];
    wire        i7      = instr_i[7];
    wire [5:0]  i30_25  = instr_i[30:25];
    wire [3:0]  i11_8   = instr_i[11:8];
    wire [19:0] i31_12  = instr_i[31:12];
    wire [7:0]  i19_12  = instr_i[19:12];
    wire        i20     = instr_i[20];
    wire [9:0]  i30_21  = instr_i[30:21];

    // --- 2. Immediate Generation ---
    always_comb begin
        // Default to zero to prevent synthesis latches
        imm_o = '0;

        case (op_o)
            OPCODE_R_TYPE: begin
                imm_o = '0;
            end
            // 20 bit sign extension 12 bit signed immediate 
            OPCODE_I_TYPE_ALU, OPCODE_I_TYPE_LOAD, OPCODE_I_TYPE_JALR: begin
                imm_o = { {20{i31}}, i31_20 };
            end
            // 20 bit sign extension + 5 lower bits of immediate are in rs2 field, 7 upper bits are in rd field 
            OPCODE_S_TYPE: begin
                imm_o = { {20{i31}}, i31_25, i11_7 };
            end
            // 19 bit sign extension + 12 bit immediate + 1 bit zero extension
            OPCODE_B_TYPE: begin
                imm_o = { {19{i31}}, i31, i7, i30_25, i11_8, 1'b0 };
            end
            // 20 bit upper immediate + 12 bit zero extension
            OPCODE_U_TYPE_LUI, OPCODE_U_TYPE_AUIPC: begin
                imm_o = { i31_12, 12'b0 };
            end
            // 11 bit sign extension + 20 immeidiate bits + 1 bit zero extension
            OPCODE_J_TYPE: begin
                imm_o = { {11{i31}}, i31, i19_12, i20, i30_21, 1'b0 };
            end

            default: begin
                imm_o = '0;
            end
        endcase
    end

endmodule


// =============================================================================
 //  RISC-V Base Opcodes [6:0] ---
       //  OPCODE_R_TYPE       = 7'h33,  // 0110011 (add, sub, etc.)
       //  OPCODE_I_TYPE_ALU   = 7'h13,  // 0010011 (addi, slli, etc.)
       //  OPCODE_I_TYPE_LOAD  = 7'h03,  // 0000011 (lw, lh, lb)
       //  OPCODE_I_TYPE_JALR  = 7'h67,  // 1100111 (jalr)
       //  OPCODE_S_TYPE       = 7'h23,  // 0100011 (sw, sh, sb)
       //  OPCODE_B_TYPE       = 7'h63,  // 1100011 (beq, bne, etc.)
       //  OPCODE_U_TYPE_LUI   = 7'h37,  // 0110111 (lui)
       //  OPCODE_U_TYPE_AUIPC = 7'h17,  // 0010111 (auipc)
       //  OPCODE_J_TYPE       = 7'h6F   // 1101111 (jal)
// =============================================================================