import cpu_sv_package::*;

module alu_in_muxes #(
    parameter int WIDTH = 32
)(
    // Data Inputs
    input  logic [WIDTH-1:0] pc_curr_i,
    input  logic [WIDTH-1:0] rs1_val_i,
    input  logic [WIDTH-1:0] rs2_val_i,
    input  logic [WIDTH-1:0] imm_i,

    // Control Inputs (Using strongly-typed Enums)
    input  sel_alu_a_e       s1_sel_i,
    input  sel_alu_b_e       s2_sel_i,

    // Data Outputs
    output logic [WIDTH-1:0] alu_a_o,
    output logic [WIDTH-1:0] alu_b_o
);

    // --- Mux A: 3-to-1 Selection ---
    always_comb begin
        unique case (s1_sel_i)
            OP_A_PC:   alu_a_o = pc_curr_i;
            OP_A_RS1:  alu_a_o = rs1_val_i;
            OP_A_ZERO: alu_a_o = '0;
            default:   alu_a_o = '0;
        endcase
    end

    // --- Mux B: 2-to-1 Selection ---
    // Synthesizes to the same 2-to-1 mux as unique case (no unused 1-bit select states)
    // and propagates X on unknown s2_sel_i instead of masking bugs with default '0, so that we can catch them in simulation.
    assign alu_b_o = (s2_sel_i == OP_B_IMM) ? imm_i : rs2_val_i;

endmodule

// =============================================================================
// ALU Input Multiplexer Case Mapping (RV32I)
// =============================================================================
// Mux A (s1_sel_i -> alu_a_o):
//   - OP_A_PC   (pc_curr_i) : AUIPC (computes PC + imm)
//   - OP_A_RS1  (rs1_val_i) : R-type (ADD, SUB, AND, OR, XOR, SLL, SRL, SRA, SLT, SLTU)
//                             I-type ALU (ADDI, ANDI, ORI, XORI, SLLI, SRLI, SRAI, SLTI, SLTIU)
//                             Loads (LB, LH, LW, LBU, LHU) — base addr + offset
//                             Stores (SB, SH, SW) — base addr + offset
//                             Branches (BEQ, BNE, BLT, BGE, BLTU, BGEU) — rs1 vs rs2 flags
//                             JALR — target addr (rs1 + imm)
//   - OP_A_ZERO (32'h0)     : LUI (passes imm through ALU as 0 + imm)
//   - default   (32'h0)     : Unused select code (2'b11) / safety default
//
// Mux B (s2_sel_i -> alu_b_o):
//   - OP_B_RS2  (rs2_val_i) : R-type ALU instructions
//                             Branches (BEQ, BNE, BLT, BGE, BLTU, BGEU)
//   - OP_B_IMM  (imm_i)     : I-type ALU instructions
//                             Loads (LB, LH, LW, LBU, LHU)
//                             Stores (SB, SH, SW)
//                             U-type (LUI, AUIPC)
//                             JALR
// =============================================================================