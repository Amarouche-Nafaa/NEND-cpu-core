`timescale 1ns/1ps

module next_pc_logic (
    input  logic [31:0] pc_curr_i,    // Current PC value
    input  logic [31:0] pc_plus_4_i,  // PC + 4
    input  logic [31:0] imm_i,       // Immediate value
    input  logic [31:0] alu_res_i,   // ALU result
    input  logic [1:0]  pc_src_i,   // PC source selection

    output logic [31:0] pc_next_o
);

    // Internal wires
    logic [31:0] branch_target;
    logic [31:0] jalr_target;

    // --- Internal Hardware: Branch Target Adder ---
    assign branch_target = pc_curr_i + imm_i;  //imm_i already has been sign-extended and cleared the LSB in the decoder

    // --- Internal Hardware: JALR LSB Masking ---
    // Physically disconnects the 0th wire and solders it to ground
    assign jalr_target = alu_res_i & 32'hFFFFFFFE;

    // --- 3:1 Mux Selection Logic ---
    always_comb begin
        unique case (pc_src_i)
            2'b10:   pc_next_o = jalr_target;   // jump to ALU result with LSB cleared (JALR)
            2'b01:   pc_next_o = branch_target;   // jump to branch target
            2'b00:   pc_next_o = pc_plus_4_i;     // fall through to PC + 4
            default: pc_next_o = pc_plus_4_i; // Safe fallthrough
        endcase
    end

endmodule