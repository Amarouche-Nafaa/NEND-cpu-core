`timescale 1ns/1ps

module alu
    import cpu_sv_package::*;
#(
    parameter int WIDTH = 32
)(
    input  logic [WIDTH-1:0] src1_i,
    input  logic [WIDTH-1:0] src2_i,
    input  alu_op_e          alu_op_i,

    output logic [WIDTH-1:0] res_o,
    output logic             z_o,
    output logic             s_o,
    output logic             ovfl_o,
    output logic             carry_o
);

    // 5-bit shift amount
    logic [4:0] shamt;
    assign shamt = src2_i[4:0];

    // =========================================================================
    // 1. SHARED ADDER / SUBTRACTOR (Handles ADD, SUB, SLT, SLTU)
    // =========================================================================
    logic             is_sub;
    logic [WIDTH-1:0] operand_b;
    logic [WIDTH:0]   arith_res;
    logic [WIDTH-1:0] arith_trunc;
    logic             raw_carry;
    logic             sign_src1;
    logic             sign_b;
    logic             sign_res;
    logic             ovfl_flag;
    logic             slt_bit;
    logic             sltu_bit;

    assign is_sub = (alu_op_i == ALU_SUB) ||
                    (alu_op_i == ALU_SLT) ||
                    (alu_op_i == ALU_SLTU);

    assign operand_b   = is_sub ? ~src2_i : src2_i;
    assign arith_res   = {1'b0, src1_i} + {1'b0, operand_b} + {{WIDTH{1'b0}}, is_sub};
    assign arith_trunc = arith_res[WIDTH-1:0];
    assign raw_carry   = arith_res[WIDTH];
    assign sign_src1   = src1_i[WIDTH-1];
    assign sign_b      = operand_b[WIDTH-1];
    assign sign_res    = arith_res[WIDTH-1];

    assign ovfl_flag   = (sign_src1 == sign_b) && (sign_res != sign_src1);
    assign slt_bit     = sign_res ^ ovfl_flag;
    assign sltu_bit    = ~raw_carry;

    // =========================================================================
    // 2. SINGLE SHARED BARREL SHIFTER (Handles SLL, SRL, SRA)
    // =========================================================================
    logic is_left, is_arith;
    assign is_left  = (alu_op_i == ALU_SLL);
    assign is_arith = (alu_op_i == ALU_SRA);

    // Conditionally bit-reverse input for left shifts (WIDTH 2:1 muxes;
    // smaller than instantiating a second full barrel shifter)
    logic [WIDTH-1:0] shift_in;
    genvar i;
    generate
        for (i = 0; i < WIDTH; i++) begin : gen_rev_in
            assign shift_in[i] = is_left ? src1_i[WIDTH - 1 - i] : src1_i[i];
        end
    endgenerate

    // Single signed/unsigned right barrel shifter (slice avoids WIDTH'() cast quirk in Icarus)
    logic signed [WIDTH:0] shift_ext;
    logic signed [WIDTH:0] shift_shifted;
    logic [WIDTH-1:0]      shift_raw;

    assign shift_ext     = {(is_arith & sign_src1), shift_in};
    assign shift_shifted = shift_ext >>> shamt;
    assign shift_raw     = shift_shifted[WIDTH-1:0];

    // Conditionally reverse output back for left shifts
    logic [WIDTH-1:0] shift_res;
    generate
        for (i = 0; i < WIDTH; i++) begin : gen_rev_out
            assign shift_res[i] = is_left ? shift_raw[WIDTH - 1 - i] : shift_raw[i];
        end
    endgenerate

    // =========================================================================
    // 3. OUTPUT MUX & FLAGS
    // =========================================================================
    always_comb begin
        res_o   = '0;
        carry_o = 1'b0;
        ovfl_o  = 1'b0;

        case (alu_op_i)
            ALU_ADD,
            ALU_SUB: begin
                res_o   = arith_trunc;
                carry_o = raw_carry;
                ovfl_o  = ovfl_flag;
            end
            ALU_SLT:  res_o = {{(WIDTH-1){1'b0}}, slt_bit};
            ALU_SLTU: res_o = {{(WIDTH-1){1'b0}}, sltu_bit};
            ALU_SLL,
            ALU_SRL,
            ALU_SRA:  res_o = shift_res;
            ALU_XOR:  res_o = src1_i ^ src2_i;
            ALU_OR:   res_o = src1_i | src2_i;
            ALU_AND:  res_o = src1_i & src2_i;
            default:  res_o = src2_i;
        endcase

        // Fast zero check bypasses adder carry chain on SUB/BEQ/BNE,
        // while keeping full res_o == '0 evaluation for all other ops (including SLT/SLTU)
        z_o = (alu_op_i == ALU_SUB) ? (src1_i == src2_i) : (res_o == '0);
    end

    assign s_o = res_o[WIDTH-1];

endmodule
