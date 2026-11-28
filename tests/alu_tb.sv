`timescale 1ns/1ps
import cpu_sv_package::*;

module alu_tb;

    localparam int WIDTH = 32;

    // DUT Signals
    logic [WIDTH-1:0] src1_i;
    logic [WIDTH-1:0] src2_i;
    alu_op_e          alu_op_i;

    logic [WIDTH-1:0] res_o;
    logic             z_o;
    logic             s_o;
    logic             ovfl_o;
    logic             carry_o;

    // Instantiate Device Under Test (DUT)
    alu #(
        .WIDTH(WIDTH)
    ) dut (
        .src1_i  (src1_i),
        .src2_i  (src2_i),
        .alu_op_i(alu_op_i),
        .res_o   (res_o),
        .z_o     (z_o),
        .s_o     (s_o),
        .ovfl_o  (ovfl_o),
        .carry_o (carry_o)
    );

    // Statistics
    int total_tests = 0;
    int error_count = 0;

    // =========================================================================
    // GOLDEN REFERENCE MODEL & SELF-CHECKER TASK
    // =========================================================================
    task automatic check_alu(
        input alu_op_e          op,
        input logic [WIDTH-1:0] a,
        input logic [WIDTH-1:0] b,
        input string            test_name
    );
        logic [WIDTH-1:0] exp_res;
        logic             exp_z;
        logic             exp_s;
        logic             exp_ovfl;
        logic             exp_carry;
        logic [WIDTH:0]   temp_arith;
        logic [4:0]       shamt;

        begin
            // Drive inputs
            alu_op_i = op;
            src1_i   = a;
            src2_i   = b;
            #1; // Allow combinational logic to settle

            // Initialize expected outputs
            exp_res   = '0;
            exp_ovfl  = 1'b0;
            exp_carry = 1'b0;
            shamt     = b[4:0];

            case (op)
                ALU_ADD: begin
                    temp_arith = {1'b0, a} + {1'b0, b};
                    exp_res    = temp_arith[WIDTH-1:0];
                    exp_carry  = temp_arith[WIDTH];
                    exp_ovfl   = (a[WIDTH-1] == b[WIDTH-1]) && (exp_res[WIDTH-1] != a[WIDTH-1]);
                end
                ALU_SUB: begin
                    temp_arith = {1'b0, a} + {1'b0, ~b} + 33'd1;
                    exp_res    = temp_arith[WIDTH-1:0];
                    exp_carry  = temp_arith[WIDTH];
                    exp_ovfl   = (a[WIDTH-1] != b[WIDTH-1]) && (exp_res[WIDTH-1] != a[WIDTH-1]);
                end
                ALU_SLL:  exp_res = a << shamt;
                ALU_SLT:  exp_res = ($signed(a) < $signed(b)) ? 32'd1 : 32'd0;
                ALU_SLTU: exp_res = (a < b) ? 32'd1 : 32'd0;
                ALU_XOR:  exp_res = a ^ b;
                ALU_SRL:  exp_res = a >> shamt;
                ALU_SRA:  exp_res = $unsigned($signed(a) >>> shamt);
                ALU_OR:   exp_res = a | b;
                ALU_AND:  exp_res = a & b;
                default:  exp_res = b; // LUI pass-through
            endcase

            exp_z = (exp_res == '0);
            exp_s = exp_res[WIDTH-1];

            total_tests++;

            // Compare DUT vs Golden Model
            if ((res_o   !== exp_res)   ||
                (z_o     !== exp_z)     ||
                (s_o     !== exp_s)     ||
                (ovfl_o  !== exp_ovfl)  ||
                (carry_o !== exp_carry)) begin

                $display("[FAIL] Test #%0d (%s) | OP=%0d | A=0x%08h B=0x%08h",
                         total_tests, test_name, op, a, b);
                $display("       EXP: res=0x%08h z=%b s=%b ovfl=%b carry=%b",
                         exp_res, exp_z, exp_s, exp_ovfl, exp_carry);
                $display("       GOT: res=0x%08h z=%b s=%b ovfl=%b carry=%b",
                         res_o, z_o, s_o, ovfl_o, carry_o);
                error_count++;
            end
        end
    endtask

    // =========================================================================
    // TEST VECTORS
    // =========================================================================
    initial begin
        // Corner-case operand pool
        logic [WIDTH-1:0] corners [10] = '{
            32'h0000_0000, // Zero
            32'h0000_0001, // One
            32'hFFFF_FFFF, // -1 / Max Unsigned
            32'h7FFF_FFFF, // Max Signed Positive (INT_MAX)
            32'h8000_0000, // Min Signed Negative (INT_MIN)
            32'h8000_0001, // INT_MIN + 1
            32'h5555_5555, // Alternating 0101...
            32'hAAAA_AAAA, // Alternating 1010...
            32'h0000_001F, // Max shift amount (31)
            32'hFFFF_FFE0  // Upper bits set, shift amount = 0
        };

        alu_op_e all_ops [10] = '{
            ALU_ADD, ALU_SUB, ALU_SLL, ALU_SLT, ALU_SLTU,
            ALU_XOR, ALU_SRL, ALU_SRA, ALU_OR,  ALU_AND
        };

        $display("=========================================================");
        $display(" Starting RV32I ALU Self-Checking Verification");
        $display("=========================================================");

        // 1. Exhaustive Corner-Case Matrix (10 ops x 10 x 10 = 1,000 tests)
        foreach (all_ops[op_idx]) begin
            foreach (corners[i]) begin
                foreach (corners[j]) begin
                    check_alu(all_ops[op_idx], corners[i], corners[j], "Corner Matrix");
                end
            end
        end

        // 2. Barrel Shifter Full Sweep (Every shift amount 0..31)
        for (int sh = 0; sh < 32; sh++) begin
            check_alu(ALU_SLL, 32'h8000_0001, sh, "SLL Sweep");
            check_alu(ALU_SRL, 32'h8000_0001, sh, "SRL Sweep");
            check_alu(ALU_SRA, 32'h8000_0001, sh, "SRA Negative Sweep");
            check_alu(ALU_SRA, 32'h7FFF_FFFF, sh, "SRA Positive Sweep");
        end

        // 3. Default / LUI Pass-Through & Flag Gating Check
        check_alu(alu_op_e'(4'd15), 32'hDEAD_BEEF, 32'h1234_5678, "Default LUI Pass-through");
        check_alu(alu_op_e'(4'd15), 32'hFFFF_FFFF, 32'h0000_0000, "Default Zero Flag Check");

        // 4. Constrained-Random Fuzzing (5,000 tests)
        for (int r = 0; r < 5000; r++) begin
            alu_op_e          rand_op;
            logic [WIDTH-1:0] rand_a, rand_b;

            rand_op = all_ops[$urandom_range(0, 9)];
            rand_a  = $urandom();
            // Bias shift amounts to 0..31 half the time so shifts get deep coverage
            rand_b  = ($urandom_range(0, 1)) ? $urandom() : {27'd0, 5'($urandom_range(0, 31))};

            check_alu(rand_op, rand_a, rand_b, "Random Fuzz");
        end

        // =====================================================================
        // FINAL SUMMARY
        // =====================================================================
        $display("=========================================================");
        if (error_count == 0) begin
            $display(" [PASS] ALL %0d TESTS PASSED WITH 0 ERRORS!", total_tests);
        end else begin
            $display(" [FAIL] %0d / %0d TESTS FAILED!", error_count, total_tests);
        end
        $display("=========================================================");

        if (error_count != 0) $fatal(1);
        $finish;
    end

endmodule
