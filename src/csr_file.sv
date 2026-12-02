`timescale 1ns/1ps

module csr_file
    import cpu_sv_package::*;
#(
    parameter logic [31:0] RESET_MTVEC = 32'h0000_0000, // Reset value for mtvec CSR
    parameter logic [31:0] HART_ID     = 32'h0000_0000 // Hardwired MHARTID CSR value
)(
    input  logic        clk_i,
    input  logic        rst_ni,

    // Zicsr Instruction Interface
    input  logic [11:0] csr_addr_i,
    input  logic        csr_re_i,
    input  logic        csr_we_i,
    input  csr_op_e     csr_op_i,
    input  csr_src_e    csr_src_sel_i,
    input  logic [31:0] rs1_val_i,
    input  logic [4:0]  uimm_i,

    // Trap & MRET Control Interface
    input  logic        trap_taken_i,
    input  logic        is_mret_i,
    input  logic [31:0] pc_curr_i,
    input  logic [31:0] trap_cause_i,
    input  logic [31:0] trap_val_i,

    // Asynchronous Interrupt Lines (Active-High Level)
    input  logic        irq_soft_i,
    input  logic        irq_timer_i,
    input  logic        irq_ext_i,

    // Outputs to Datapath & Trap Controller
    output logic [31:0] csr_rdata_o,
    output logic        csr_illegal_o,
    output logic        mstatus_mie_o,
    output logic        mie_msie_o,
    output logic        mie_mtie_o,
    output logic        mie_meie_o,
    output logic [31:0] trap_target_o,
    output logic [31:0] mepc_o
);

    // =========================================================================
    // 1. ARCHITECTURAL CSR STORAGE (Minimal Flip-Flop Footprint)
    // =========================================================================
    // mstatus (0x300): M-mode only -> MIE (bit 3), MPIE (bit 7), MPP hardwired 2'b11
    logic        mstatus_mie_q;
    logic        mstatus_mpie_q;

    // mie (0x304): MSIE (bit 3), MTIE (bit 7), MEIE (bit 11)
    logic        mie_msie_q;
    logic        mie_mtie_q;
    logic        mie_meie_q;

    // mtvec (0x305): 4-byte aligned BASE [31:2] + 1-bit MODE [0] (0=Direct, 1=Vectored)
    logic [29:0] mtvec_base_q;
    logic        mtvec_vectored_q;

    // Trap Context Registers
    logic [31:0] mscratch_q;
    logic [29:0] mepc_q;     // Bits [1:0] hardwired to 2'b00 (IALIGN = 32 on RV32I)
    logic [31:0] mcause_q;
    logic [31:0] mtval_q;

    // 64-bit Hardware Performance Counters
    logic [63:0] mcycle_q;
    logic [63:0] minstret_q;

    // Assembled 32-bit CSR Read Views
    logic [31:0] mstatus_val;
    logic [31:0] mie_val;
    logic [31:0] mip_val;
    logic [31:0] mtvec_val;
    logic [31:0] mepc_val;

    assign mstatus_val = {19'b0, 2'b11, 3'b0, mstatus_mpie_q, 3'b0, mstatus_mie_q, 3'b0};
    assign mie_val     = {20'b0, mie_meie_q, 3'b0, mie_mtie_q, 3'b0, mie_msie_q, 3'b0};
    assign mip_val     = {20'b0, irq_ext_i,  3'b0, irq_timer_i, 3'b0, irq_soft_i, 3'b0};
    assign mtvec_val   = {mtvec_base_q, 1'b0, mtvec_vectored_q};
    assign mepc_val    = {mepc_q, 2'b00};

    // Export Live Control & Vector Outputs
    assign mstatus_mie_o = mstatus_mie_q;
    assign mie_msie_o    = mie_msie_q;
    assign mie_mtie_o    = mie_mtie_q;
    assign mie_meie_o    = mie_meie_q;
    assign mepc_o        = mepc_val;

    // Vectored mode (MODE=2'b01) adds 4*cause only for asynchronous interrupts (cause[31]==1)
    logic [29:0] vec_word_addr;
    assign vec_word_addr = (mtvec_vectored_q && trap_cause_i[31])
                           ? (mtvec_base_q + {26'b0, trap_cause_i[3:0]})
                           : mtvec_base_q;
    assign trap_target_o = {vec_word_addr, 2'b00};

    // =========================================================================
    // 2. COMBINATIONAL READ MUX & PERMISSION CHECK
    // =========================================================================
    logic [31:0] csr_rdata_raw;
    logic        csr_exists;
    logic        is_csr_access;
    logic        is_csr_ro;

    assign is_csr_access = csr_re_i | csr_we_i;
    assign is_csr_ro     = (csr_addr_i[11:10] == 2'b11);

    always_comb begin
        csr_rdata_raw = '0;
        csr_exists    = 1'b1;

        unique case (csr_addr_i)
            // Machine Information Registers (Read-Only)
            CSR_MVENDORID: csr_rdata_raw = 32'h0000_0000;
            CSR_MARCHID:   csr_rdata_raw = 32'h0000_0000;
            CSR_MIMPID:    csr_rdata_raw = 32'h0000_0001;
            CSR_MHARTID:   csr_rdata_raw = HART_ID;

            // Machine Trap Setup
            CSR_MSTATUS:   csr_rdata_raw = mstatus_val;
            CSR_MISA:      csr_rdata_raw = 32'h4000_0100; // RV32I (MXL=1, I=1)
            CSR_MIE:       csr_rdata_raw = mie_val;
            CSR_MTVEC:     csr_rdata_raw = mtvec_val;
            CSR_MSTATUSH:  csr_rdata_raw = 32'h0000_0000;

            // Machine Trap Handling
            CSR_MSCRATCH:  csr_rdata_raw = mscratch_q;
            CSR_MEPC:      csr_rdata_raw = mepc_val;
            CSR_MCAUSE:    csr_rdata_raw = mcause_q;
            CSR_MTVAL:     csr_rdata_raw = mtval_q;
            CSR_MIP:       csr_rdata_raw = mip_val;

            // Machine Counters (RW) & Unprivileged Counter Shadows (RO)
            CSR_MCYCLE,
            CSR_CYCLE:     csr_rdata_raw = mcycle_q[31:0];
            CSR_MCYCLEH,
            CSR_CYCLEH:    csr_rdata_raw = mcycle_q[63:32];
            CSR_MINSTRET,
            CSR_INSTRET:   csr_rdata_raw = minstret_q[31:0];
            CSR_MINSTRETH,
            CSR_INSTRETH:  csr_rdata_raw = minstret_q[63:32];

            default: begin
                csr_rdata_raw = '0;
                csr_exists    = 1'b0;
            end
        endcase
    end

    // Gate output with csr_re_i (honors CSRRW/CSRRWI rd==x0 read suppression)
    assign csr_rdata_o   = csr_re_i ? csr_rdata_raw : '0;

    // Trap on unimplemented CSR access or any write attempt to a read-only CSR
    assign csr_illegal_o = (is_csr_access && ~csr_exists) || (csr_we_i && is_csr_ro);

    // =========================================================================
    // 3. SHARED READ-MODIFY-WRITE (RMW) COMPUTATION
    // =========================================================================
    logic [31:0] csr_operand;
    logic [31:0] csr_wval;

    assign csr_operand = (csr_src_sel_i == CSR_SRC_UIMM) ? {27'b0, uimm_i} : rs1_val_i;

    always_comb begin
        unique case (csr_op_i)
            CSR_RW:  csr_wval = csr_operand;
            CSR_RS:  csr_wval = csr_rdata_raw | csr_operand;
            CSR_RC:  csr_wval = csr_rdata_raw & ~csr_operand;
            default: csr_wval = csr_operand;
        endcase
    end

    // =========================================================================
    // 4. SEQUENTIAL STATE UPDATES (Priority: Trap > MRET > Software CSR Write)
    // =========================================================================
    logic sw_csr_write;
    assign sw_csr_write = csr_we_i && !trap_taken_i && !is_mret_i;

    always_ff @(posedge clk_i or negedge rst_ni) begin
        if (!rst_ni) begin
            mstatus_mie_q    <= 1'b0;
            mstatus_mpie_q   <= 1'b0;
            mie_msie_q       <= 1'b0;
            mie_mtie_q       <= 1'b0;
            mie_meie_q       <= 1'b0;
            mtvec_base_q     <= RESET_MTVEC[31:2];
            mtvec_vectored_q <= RESET_MTVEC[0];
            mscratch_q       <= '0;
            mepc_q           <= '0;
            mcause_q         <= '0;
            mtval_q          <= '0;
            mcycle_q         <= '0;
            minstret_q       <= '0;
        end else begin
            // --- 64-bit Cycle Counter ---
            if (sw_csr_write && (csr_addr_i == CSR_MCYCLE)) begin
                mcycle_q[31:0] <= csr_wval;
            end else if (sw_csr_write && (csr_addr_i == CSR_MCYCLEH)) begin
                mcycle_q[63:32] <= csr_wval;
            end else begin
                mcycle_q <= mcycle_q + 64'd1;
            end

            // --- 64-bit Retired Instruction Counter ---
            if (sw_csr_write && (csr_addr_i == CSR_MINSTRET)) begin
                minstret_q[31:0] <= csr_wval;
            end else if (sw_csr_write && (csr_addr_i == CSR_MINSTRETH)) begin
                minstret_q[63:32] <= csr_wval;
            end else if (!trap_taken_i) begin
                minstret_q <= minstret_q + 64'd1;
            end

            // --- Architectural Trap / MRET / CSR Write State Machine ---
            if (trap_taken_i) begin
                mepc_q         <= pc_curr_i[31:2];
                mcause_q       <= trap_cause_i;
                mtval_q        <= trap_val_i;
                mstatus_mpie_q <= mstatus_mie_q;
                mstatus_mie_q  <= 1'b0;
            end else if (is_mret_i) begin
                mstatus_mie_q  <= mstatus_mpie_q;
                mstatus_mpie_q <= 1'b1;
            end else if (csr_we_i) begin
                case (csr_addr_i)
                    CSR_MSTATUS: begin
                        mstatus_mie_q  <= csr_wval[3];
                        mstatus_mpie_q <= csr_wval[7];
                    end
                    CSR_MIE: begin
                        mie_msie_q <= csr_wval[3];
                        mie_mtie_q <= csr_wval[7];
                        mie_meie_q <= csr_wval[11];
                    end
                    CSR_MTVEC: begin
                        mtvec_base_q     <= csr_wval[31:2];
                        mtvec_vectored_q <= csr_wval[0];
                    end
                    CSR_MSCRATCH: mscratch_q <= csr_wval;
                    CSR_MEPC:     mepc_q     <= csr_wval[31:2];
                    CSR_MCAUSE:   mcause_q   <= csr_wval;
                    CSR_MTVAL:    mtval_q    <= csr_wval;
                    default: begin
                        // WARL fixed/RO-bit registers (misa, mstatush, mip) ignore writes cleanly
                    end
                endcase
            end
        end
    end

endmodule
