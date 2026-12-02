`timescale 1ns/1ps
import cpu_sv_package::*;

module alu_in_muxes_tb;

    localparam int WIDTH = 32;

    // 1. Testbench signals
    logic [WIDTH-1:0] pc_curr_i;
    logic [WIDTH-1:0] rs1_val_i;
    logic [WIDTH-1:0] rs2_val_i;
    logic [WIDTH-1:0] imm_i;
    sel_alu_a_e       s1_sel_i;
    sel_alu_b_e       s2_sel_i;
    logic [WIDTH-1:0] alu_a_o;
    logic [WIDTH-1:0] alu_b_o;

    int test_count  = 0;
    int error_count = 0;

    // 2. DUT instantiation
    alu_in_muxes #(
        .WIDTH (WIDTH)
    ) dut (
        .pc_curr_i (pc_curr_i),
        .rs1_val_i (rs1_val_i),
        .rs2_val_i (rs2_val_i),
        .imm_i     (imm_i),
        .s1_sel_i  (s1_sel_i),
        .s2_sel_i  (s2_sel_i),
        .alu_a_o   (alu_a_o),
        .alu_b_o   (alu_b_o)
    );

    // 3. Golden reference models
    function automatic logic [WIDTH-1:0] expected_alu_a(
        input logic [WIDTH-1:0] pc,
        input logic [WIDTH-1:0] rs1,
        input logic [1:0]       sel_a
    );
        case (sel_a)
            OP_A_PC:   return pc;
            OP_A_RS1:  return rs1;
            OP_A_ZERO: return '0;
            default:   return '0;
        endcase
    endfunction

    function automatic logic [WIDTH-1:0] expected_alu_b(
        input logic [WIDTH-1:0] rs2,
        input logic [WIDTH-1:0] imm,
        input logic             sel_b
    );
        // Matches Verilog ternary 4-state semantics when sel_b is X or Z
        return (sel_b == OP_B_IMM) ? imm : rs2;
    endfunction

    // 4. Self-checking drive & verify task
    task automatic check_muxes(
        input logic [WIDTH-1:0] pc,
        input logic [WIDTH-1:0] rs1,
        input logic [WIDTH-1:0] rs2,
        input logic [WIDTH-1:0] imm,
        input logic [1:0]       sel_a,
        input logic             sel_b
    );
        logic [WIDTH-1:0] exp_a;
        logic [WIDTH-1:0] exp_b;

        pc_curr_i = pc;
        rs1_val_i = rs1;
        rs2_val_i = rs2;
        imm_i     = imm;
        s1_sel_i  = sel_alu_a_e'(sel_a);
        s2_sel_i  = sel_alu_b_e'(sel_b);
        #1; // Allow combinational logic to settle

        exp_a = expected_alu_a(pc, rs1, sel_a);
        exp_b = expected_alu_b(rs2, imm, sel_b);
        test_count++;

        if (alu_a_o !== exp_a) begin
            $display("FAIL [t=%0t] Mux A | sel_a=%b | exp=0x%08h, got=0x%08h",
                     $time, sel_a, exp_a, alu_a_o);
            error_count++;
        end

        if (alu_b_o !== exp_b) begin
            $display("FAIL [t=%0t] Mux B | sel_b=%b | exp=0x%08h, got=0x%08h",
                     $time, sel_b, exp_b, alu_b_o);
            error_count++;
        end
    endtask

    // 5. Stimulus
    initial begin
        $dumpfile("build/alu_in_muxes_waves.vcd");
        $dumpvars(0, alu_in_muxes_tb);

        // --- A. All 6 valid (s1_sel_i, s2_sel_i) combinations ---
        // Distinct values on every input catch any swapped/miswired ports
        check_muxes(32'h0000_1000, 32'hAAAA_AAAA, 32'h5555_5555, 32'h1234_5678, OP_A_PC,   OP_B_RS2);
        check_muxes(32'h0000_1000, 32'hAAAA_AAAA, 32'h5555_5555, 32'h1234_5678, OP_A_PC,   OP_B_IMM);
        check_muxes(32'h0000_1000, 32'hAAAA_AAAA, 32'h5555_5555, 32'h1234_5678, OP_A_RS1,  OP_B_RS2);
        check_muxes(32'h0000_1000, 32'hAAAA_AAAA, 32'h5555_5555, 32'h1234_5678, OP_A_RS1,  OP_B_IMM);
        check_muxes(32'h0000_1000, 32'hAAAA_AAAA, 32'h5555_5555, 32'h1234_5678, OP_A_ZERO, OP_B_RS2);
        check_muxes(32'h0000_1000, 32'hAAAA_AAAA, 32'h5555_5555, 32'h1234_5678, OP_A_ZERO, OP_B_IMM);

        // --- B. Data boundary & bit-pattern edge cases ---
        check_muxes(32'h0000_0000, 32'hFFFF_FFFF, 32'h0000_0000, 32'hFFFF_FFFF, OP_A_PC,   OP_B_RS2);
        check_muxes(32'hFFFF_FFFF, 32'h0000_0000, 32'hFFFF_FFFF, 32'h0000_0000, OP_A_RS1,  OP_B_IMM);
        check_muxes(32'h8000_0000, 32'h7FFF_FFFF, 32'h0000_0001, 32'h8000_0000, OP_A_PC,   OP_B_IMM);
        check_muxes(32'h0000_0001, 32'h8000_0000, 32'h7FFF_FFFF, 32'h0000_0001, OP_A_RS1,  OP_B_RS2);

        // --- C. Undefined binary select for Mux A (2'b11) ---
        check_muxes(32'hDEAD_BEEF, 32'hCAFE_BABE, 32'h1111_2222, 32'h3333_4444, 2'b11, OP_B_RS2);
        check_muxes(32'hDEAD_BEEF, 32'hCAFE_BABE, 32'h1111_2222, 32'h3333_4444, 2'b11, OP_B_IMM);

        // --- D. All 12 X/Z select combinations for Mux A (s1_sel_i) ---
        begin
            logic [3:0] states;
            logic [1:0] sel_a_4state;
            states = 4'b01xz;
            for (int msb = 0; msb < 4; msb++) begin
                for (int lsb = 0; lsb < 4; lsb++) begin
                    sel_a_4state = {states[msb], states[lsb]};
                    if (!(sel_a_4state === 2'b00 || sel_a_4state === 2'b01 ||
                          sel_a_4state === 2'b10 || sel_a_4state === 2'b11)) begin
                        check_muxes(32'hAAAA_AAAA, 32'h5555_5555, 32'h1234_5678, 32'h8765_4321,
                                    sel_a_4state, OP_B_RS2);
                    end
                end
            end
        end

        // --- E. Undefined X/Z select states for Mux B (s2_sel_i) ---
        // Differing inputs (bits that differ become X) and matching inputs (bits stay resolved)
        check_muxes(32'h0000_1000, 32'hAAAA_AAAA, 32'hF0F0_0F0F, 32'hF0F0_F0F0, OP_A_RS1, 1'bx);
        check_muxes(32'h0000_1000, 32'hAAAA_AAAA, 32'hF0F0_0F0F, 32'hF0F0_F0F0, OP_A_RS1, 1'bz);
        check_muxes(32'h0000_1000, 32'hAAAA_AAAA, 32'hCAFE_BABE, 32'hCAFE_BABE, OP_A_RS1, 1'bx);
        check_muxes(32'h0000_1000, 32'hAAAA_AAAA, 32'hCAFE_BABE, 32'hCAFE_BABE, OP_A_RS1, 1'bz);

        // --- F. 100 Randomized stress tests ---
        for (int i = 0; i < 100; i++) begin
            check_muxes(
                $urandom(),
                $urandom(),
                $urandom(),
                $urandom(),
                $urandom() & 2'b11,
                $urandom() & 1'b1
            );
        end

        // Final summary
        if (error_count == 0) begin
            $display("PASS: All %0d tests passed.", test_count);
        end else begin
            $display("FAIL: %0d / %0d tests failed.", error_count, test_count);
            $fatal(1);
        end

        $finish;
    end

endmodule
