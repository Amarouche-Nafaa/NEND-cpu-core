`timescale 1ns/1ps
import cpu_sv_package::*;

module rf_wb_mux_tb;

    // Testbench signals
    logic [31:0] alu_res_i;
    logic [31:0] lau_res_i;
    logic [31:0] pc_plus_4_i;
    wb_sel_e     d2r_sel_i;
    logic [31:0] rf_wd_o;

    int test_count  = 0;
    int error_count = 0;

    // DUT instantiation
    rf_wb_mux dut (
        .alu_res_i   (alu_res_i),
        .lau_res_i   (lau_res_i),
        .pc_plus_4_i (pc_plus_4_i),
        .d2r_sel_i   (d2r_sel_i),
        .rf_wd_o     (rf_wd_o)
    );

    // Golden reference model
    function automatic logic [31:0] expected_out(
        input logic [31:0] alu,
        input logic [31:0] lau,
        input logic [31:0] pc4,
        input logic [1:0]  sel
    );
        case (sel)
            SEL_ALU: return alu;
            SEL_LAU: return lau;
            SEL_PC4: return pc4;
            default: return 32'h0;
        endcase
    endfunction

    // Drive inputs and check output
    task automatic check_mux(
        input logic [31:0] alu,
        input logic [31:0] lau,
        input logic [31:0] pc4,
        input logic [1:0]  sel
    );
        logic [31:0] exp;
        alu_res_i   = alu;
        lau_res_i   = lau;
        pc_plus_4_i = pc4;
        d2r_sel_i   = wb_sel_e'(sel);
        #1;

        exp = expected_out(alu, lau, pc4, sel);
        test_count++;

        if (rf_wd_o !== exp) begin
            $display("FAIL [t=%0t] sel=%b | exp=0x%08h, got=0x%08h",
                     $time, sel, exp, rf_wd_o);
            error_count++;
        end
    endtask

    initial begin
        $dumpfile("build/rf_wb_mux_waves.vcd");
        $dumpvars(0, rf_wb_mux_tb);

        // 1. Directed tests (all 4 binary select cases + edge patterns)
        check_mux(32'hAAAA_AAAA, 32'h5555_5555, 32'h1234_5678, SEL_ALU);
        check_mux(32'hAAAA_AAAA, 32'h5555_5555, 32'h1234_5678, SEL_LAU);
        check_mux(32'hAAAA_AAAA, 32'h5555_5555, 32'h1234_5678, SEL_PC4);
        check_mux(32'hAAAA_AAAA, 32'h5555_5555, 32'h1234_5678, 2'b11);
        check_mux(32'h0000_0000, 32'hFFFF_FFFF, 32'h0000_0004, SEL_LAU);

        // 2. All 12 X/Z select combinations
        begin
            logic [3:0] states;
            logic [1:0] sel_4state;
            states = 4'b01xz;
            for (int msb = 0; msb < 4; msb++) begin
                for (int lsb = 0; lsb < 4; lsb++) begin
                    sel_4state = {states[msb], states[lsb]};
                    if (!(sel_4state === 2'b00 || sel_4state === 2'b01 ||
                          sel_4state === 2'b10 || sel_4state === 2'b11)) begin
                        check_mux(32'hAAAA_AAAA, 32'h5555_5555, 32'h1234_5678, sel_4state);
                    end
                end
            end
        end

        // 3. Randomized tests
        for (int i = 0; i < 100; i++) begin
            check_mux($urandom(), $urandom(), $urandom(), $urandom() & 2'b11);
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
