`timescale 1ns/1ps

module rf_wb_mux
    import cpu_sv_package::*;
#(
    parameter int WIDTH = 32
)(
    input  logic [WIDTH-1:0] alu_res_i,
    input  logic [WIDTH-1:0] lau_res_i,
    input  logic [WIDTH-1:0] pc_plus_4_i,
    input  logic [WIDTH-1:0] csr_rdata_i,
    input  wb_sel_e          d2r_sel_i,
    output logic [WIDTH-1:0] rf_wd_o
);

    always_comb begin
        unique case (d2r_sel_i)
            SEL_ALU: rf_wd_o = alu_res_i;
            SEL_LAU: rf_wd_o = lau_res_i;
            SEL_PC4: rf_wd_o = pc_plus_4_i;
            SEL_CSR: rf_wd_o = csr_rdata_i;
            default: rf_wd_o = '0;
        endcase
    end

endmodule

// =============================================================================
// Module: rf_wb_mux
// Description:
//   Write-back multiplexer for the Register File write data port (rf_wd_o).
//   Selects the source data to be written into the destination register (rd)
//   based on the control signal d2r_sel_i:
//     - 2'b00 : ALU result (alu_res_i) — R-type, I-type, LUI, AUIPC
//     - 2'b01 : Load data (lau_res_i)  — Load instructions (LB, LH, LW, etc.)
//     - 2'b10 : PC + 4 (pc_plus_4_i)   — Jump return address (JAL, JALR)
//     - 2'b11 : 32'h0                  — Reserved for CSR read data (Zicsr)
// =============================================================================
