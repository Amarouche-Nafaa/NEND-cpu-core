`timescale 1ns/1ps

module decoder
    import cpu_sv_package::*;
(
    input  logic [31:0] instr_i,

    // Wire Stripper Outputs
    output opcode_e     op_o,
    output logic [4:0]  rd_o,
    output logic [2:0]  f3_o,
    output logic [4:0]  rs1_o,
    output logic [4:0]  rs2_o,
    output logic [6:0]  f7_o,
    output logic [11:0] csr_addr_o,

    // Immediate Generation Output
    output logic [31:0] imm_o
);

    // --- 1. The Wire Stripper ---
    opcode_e op;
    assign op         = opcode_e'(instr_i[6:0]);
    assign op_o       = op;
    assign rd_o       = instr_i[11:7];
    assign f3_o       = instr_i[14:12];
    assign rs1_o      = instr_i[19:15];
    assign rs2_o      = instr_i[24:20];
    assign f7_o       = instr_i[31:25];
    assign csr_addr_o = instr_i[31:20];

    // --- Icarus Bug Fix: Pre-slice signals outside always_comb ---
    logic        i31;
    logic [11:0] i31_20;
    logic [6:0]  i31_25;
    logic [4:0]  i11_7;
    logic        i7;
    logic [5:0]  i30_25;
    logic [3:0]  i11_8;
    logic [19:0] i31_12;
    logic [7:0]  i19_12;
    logic        i20;
    logic [9:0]  i30_21;

    assign i31    = instr_i[31];
    assign i31_20 = instr_i[31:20];
    assign i31_25 = instr_i[31:25];
    assign i11_7  = instr_i[11:7];
    assign i7     = instr_i[7];
    assign i30_25 = instr_i[30:25];
    assign i11_8  = instr_i[11:8];
    assign i31_12 = instr_i[31:12];
    assign i19_12 = instr_i[19:12];
    assign i20    = instr_i[20];
    assign i30_21 = instr_i[30:21];

    // --- 2. Immediate Generation ---
    always_comb begin
        imm_o = '0;

        unique case (op)
            // I-Type: 20-bit sign extension + 12-bit signed immediate
            OPCODE_I_TYPE_ALU, OPCODE_I_TYPE_LOAD, OPCODE_I_TYPE_JALR: begin
                imm_o = { {20{i31}}, i31_20 };
            end

            // S-Type: 20-bit sign extension + imm[11:5] + imm[4:0]
            OPCODE_S_TYPE: begin
                imm_o = { {20{i31}}, i31_25, i11_7 };
            end

            // B-Type: 19-bit sign extension + 12-bit offset + 1'b0
            OPCODE_B_TYPE: begin
                imm_o = { {19{i31}}, i31, i7, i30_25, i11_8, 1'b0 };
            end

            // U-Type: 20-bit upper immediate + 12'b0
            OPCODE_U_TYPE_LUI, OPCODE_U_TYPE_AUIPC: begin
                imm_o = { i31_12, 12'b0 };
            end

            // J-Type: 11-bit sign extension + 20-bit offset + 1'b0
            OPCODE_J_TYPE: begin
                imm_o = { {11{i31}}, i31, i19_12, i20, i30_21, 1'b0 };
            end

            default: begin
                imm_o = '0;
            end
        endcase
    end

endmodule
