`timescale 1ns/1ps

module data_mem_wrapper #(
    parameter int DEPTH = 1024
)(
    input  logic        clk_i,
    input  logic [3:0]  we_i,
    input  logic [31:0] addr_i,
    input  logic [31:0] wd_i,
    output logic [31:0] rd_o
);

`ifdef USE_OPENRAM

    logic csb0;
    logic web0;

    assign csb0 = 1'b0;
    assign web0 = ~(|we_i);

    sram_4kb_32b_openram u_physical_macro (
        .clk0   (clk_i),
        .csb0   (csb0),
        .web0   (web0),
        .wmask0 (we_i),
        .addr0  (addr_i[11:2]),
        .din0   (wd_i),
        .dout0  (rd_o)
    );

`elsif FPGA_BRAM

    localparam int ADDR_BITS = $clog2(DEPTH);
    localparam logic [29:0] DEPTH_WORDS = DEPTH;
    (* ram_style = "block" *) logic [31:0] bram [0:DEPTH-1];

    logic [29:0] word_addr;
    logic        in_range;

    assign word_addr = addr_i[31:2];
    assign in_range  = (word_addr < DEPTH_WORDS);

    initial begin
        for (int i = 0; i < DEPTH; i++) bram[i] = 32'h0000_0000;
    end

    // Byte-masked synchronous write + 1-cycle synchronous read on negedge clk_i
    always_ff @(negedge clk_i) begin
        if (in_range) begin
            if (we_i[0]) bram[word_addr[ADDR_BITS-1:0]][7:0]   <= wd_i[7:0];
            if (we_i[1]) bram[word_addr[ADDR_BITS-1:0]][15:8]  <= wd_i[15:8];
            if (we_i[2]) bram[word_addr[ADDR_BITS-1:0]][23:16] <= wd_i[23:16];
            if (we_i[3]) bram[word_addr[ADDR_BITS-1:0]][31:24] <= wd_i[31:24];
            rd_o <= bram[word_addr[ADDR_BITS-1:0]];
        end else begin
            rd_o <= 32'h0000_0000;
        end
    end

`else

    data_mem_behavioral #(
        .DEPTH (DEPTH)
    ) u_behav_macro (
        .clk_i  (clk_i),
        .we_i   (we_i),
        .addr_i (addr_i),
        .wd_i   (wd_i),
        .rd_o   (rd_o)
    );

`endif

endmodule
