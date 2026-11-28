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

    // 5-bit wire for the shift amount
    logic [4:0] shamt;
    assign shamt = src2_i[4:0];

    // =========================================================================
    // 1. SHARED ADDER / SUBTRACTOR (Handles ADD, SUB, SLT, SLTU)
    // =========================================================================
    logic is_sub;
    assign is_sub = (alu_op_i == ALU_SUB)  || 
                    (alu_op_i == ALU_SLT)  || 
                    (alu_op_i == ALU_SLTU);

    logic [WIDTH-1:0] operand_b;
    logic [WIDTH:0]   arith_res;

    assign operand_b = is_sub ? ~src2_i : src2_i;
    assign arith_res = {1'b0, src1_i} + {1'b0, operand_b} + {{WIDTH{1'b0}}, is_sub};

    wire [WIDTH-1:0] arith_trunc = arith_res[WIDTH-1:0];
    wire             raw_carry   = arith_res[WIDTH];
    wire             sign_src1   = src1_i[WIDTH-1];
    wire             sign_b      = operand_b[WIDTH-1];
    wire             sign_res    = arith_res[WIDTH-1];

    wire ovfl_flag = (sign_src1 == sign_b) && (sign_res != sign_src1);
    wire slt_bit   = sign_res ^ ovfl_flag;
    wire sltu_bit  = ~raw_carry;

    // =========================================================================
    // 2. SINGLE SHARED BARREL SHIFTER (Handles SLL, SRL, SRA)
    // =========================================================================
    logic is_left, is_arith;
    assign is_left  = (alu_op_i == ALU_SLL);
    assign is_arith = (alu_op_i == ALU_SRA);

    // Bit-reverse input for left shifts (wires only, zero gate cost)
    logic [WIDTH-1:0] shift_in;
    genvar i;
    generate
        for (i = 0; i < WIDTH; i++) begin : gen_rev_in
            assign shift_in[i] = is_left ? src1_i[WIDTH - 1 - i] : src1_i[i];
        end
    endgenerate

    // Single signed/unsigned right barrel shifter
    logic signed [WIDTH:0] shift_ext;
    logic [WIDTH-1:0]      shift_raw;
    assign shift_ext = {(is_arith & sign_src1), shift_in};
    assign shift_raw = WIDTH'($unsigned(shift_ext >>> shamt));

    // Reverse output back if it was a left shift
    logic [WIDTH-1:0] shift_res;
    generate
        for (i = 0; i < WIDTH; i++) begin : gen_rev_out
            assign shift_res[i] = is_left ? shift_raw[WIDTH - 1 - i] : shift_raw[i];
        end
    endgenerate

    // =========================================================================
    // 3. OUTPUT MUX & FAST FLAGS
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

        // Fast zero check: bypasses adder carry chain on SUB/BEQ/BNE
        z_o = is_sub ? (src1_i == src2_i) : (res_o == '0);
    end

    assign s_o = res_o[WIDTH-1];

endmodule


// =============================================================================
    // alu parameters
//        ALU_ADD  = 4'd0,
//        ALU_SUB  = 4'd1,
//        ALU_SLL  = 4'd2,
//        ALU_SLT  = 4'd3,  
//        ALU_SLTU = 4'd4,  
//        ALU_XOR  = 4'd5,
//        ALU_SRL  = 4'd6,
//        ALU_SRA  = 4'd7,
//        ALU_OR   = 4'd8,
//        ALU_AND  = 4'd9
// =============================================================================


