`timescale 1ns / 1ps


module tb_nand;
    reg  a;
    reg  b;
    wire y;

    nand_gate uut (
        .a(a),
        .b(b),
        .y(y)
    );

    initial begin
        $dumpfile("nand_waves.vcd");
        $dumpvars(0, tb_nand);
        $display("Time\ta\tb\t|\ty (expected)");

        a = 0; b = 0; #10;
        $display("%0t\t%b\t%b\t|\t%b (1)", $time, a, b, y);

        a = 0; b = 1; #10;
        $display("%0t\t%b\t%b\t|\t%b (1)", $time, a, b, y);

        a = 1; b = 0; #10;
        $display("%0t\t%b\t%b\t|\t%b (1)", $time, a, b, y);

        a = 1; b = 1; #10;
        $display("%0t\t%b\t%b\t|\t%b (0)", $time, a, b, y);

        $finish;
    end
endmodule