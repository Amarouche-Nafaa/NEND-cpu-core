`timescale 1ns/1ps

package cpu_sv_package;

    // --- Write-Back Mux Selection ---
    typedef enum logic [1:0] {
        SEL_ALU = 2'b00,
        SEL_LAU = 2'b01,
        SEL_PC4 = 2'b10,
        SEL_CSR = 2'b11
    } wb_sel_e;

    // --- ALU Operand A Mux Selection ---
    typedef enum logic [1:0] {
        OP_A_PC   = 2'b00,
        OP_A_RS1  = 2'b01,
        OP_A_ZERO = 2'b10
    } sel_alu_a_e;

    // --- ALU Operand B Mux Selection ---
    typedef enum logic {
        OP_B_RS2 = 1'b0,
        OP_B_IMM = 1'b1
    } sel_alu_b_e;

    // --- ALU Operations ---
    typedef enum logic [3:0] {
        ALU_ADD  = 4'd0,
        ALU_SUB  = 4'd1,
        ALU_SLL  = 4'd2,
        ALU_SLT  = 4'd3,
        ALU_SLTU = 4'd4,
        ALU_XOR  = 4'd5,
        ALU_SRL  = 4'd6,
        ALU_SRA  = 4'd7,
        ALU_OR   = 4'd8,
        ALU_AND  = 4'd9
    } alu_op_e;

    // --- Next PC Mux Selection (BCU -> next_pc_logic) ---
    typedef enum logic [1:0] {
        PC_PLUS_4 = 2'b00,
        PC_TARGET = 2'b01,
        PC_ALU    = 2'b10
    } pc_src_e;

    // --- CSR RMW Operation (ctrl -> csr_file) ---
    typedef enum logic [1:0] {
        CSR_RW = 2'b00,
        CSR_RS = 2'b01,
        CSR_RC = 2'b10
    } csr_op_e;

    // --- CSR Write Operand Source (ctrl -> csr_file) ---
    typedef enum logic {
        CSR_SRC_RS1  = 1'b0,
        CSR_SRC_UIMM = 1'b1
    } csr_src_e;

    // --- RISC-V Base + Zicsr Opcodes [6:0] ---
    typedef enum logic [6:0] {
        OPCODE_R_TYPE       = 7'h33,  // 0110011 (add, sub, etc.)
        OPCODE_I_TYPE_ALU   = 7'h13,  // 0010011 (addi, slli, etc.)
        OPCODE_I_TYPE_LOAD  = 7'h03,  // 0000011 (lw, lh, lb)
        OPCODE_I_TYPE_JALR  = 7'h67,  // 1100111 (jalr)
        OPCODE_S_TYPE       = 7'h23,  // 0100011 (sw, sh, sb)
        OPCODE_B_TYPE       = 7'h63,  // 1100011 (beq, bne, etc.)
        OPCODE_U_TYPE_LUI   = 7'h37,  // 0110111 (lui)
        OPCODE_U_TYPE_AUIPC = 7'h17,  // 0010111 (auipc)
        OPCODE_J_TYPE       = 7'h6F,  // 1101111 (jal)
        OPCODE_MISC_MEM     = 7'h0F,  // 0001111 (fence)
        OPCODE_SYSTEM       = 7'h73   // 1110011 (ecall, ebreak, mret, zicsr)
    } opcode_e;

    // --- funct3 Encodings: Stores (SAU) ---
    typedef enum logic [2:0] {
        F3_SB = 3'b000,
        F3_SH = 3'b001,
        F3_SW = 3'b010
    } funct3_store_e;

    // --- funct3 Encodings: Loads (LAU) ---
    typedef enum logic [2:0] {
        F3_LB  = 3'b000,
        F3_LH  = 3'b001,
        F3_LW  = 3'b010,
        F3_LBU = 3'b100,
        F3_LHU = 3'b101
    } funct3_load_e;

    // --- funct3 Encodings: Branches (BCU) ---
    typedef enum logic [2:0] {
        F3_BEQ  = 3'b000,
        F3_BNE  = 3'b001,
        F3_BLT  = 3'b100,
        F3_BGE  = 3'b101,
        F3_BLTU = 3'b110,
        F3_BGEU = 3'b111
    } funct3_branch_e;

    // --- funct3 Encodings: SYSTEM / Zicsr (ctrl) ---
    typedef enum logic [2:0] {
        F3_PRIV   = 3'b000,
        F3_CSRRW  = 3'b001,
        F3_CSRRS  = 3'b010,
        F3_CSRRC  = 3'b011,
        F3_CSRRWI = 3'b101,
        F3_CSRRSI = 3'b110,
        F3_CSRRCI = 3'b111
    } funct3_csr_e;

    // --- SYSTEM funct12 Encodings (instr[31:20] when funct3 == F3_PRIV) ---
    localparam logic [11:0] SYS_ECALL  = 12'h000;
    localparam logic [11:0] SYS_EBREAK = 12'h001;
    localparam logic [11:0] SYS_MRET   = 12'h302;

    // --- Machine-Mode & Counter CSR Addresses [11:0] ---
    localparam logic [11:0] CSR_MSTATUS   = 12'h300;
    localparam logic [11:0] CSR_MISA      = 12'h301;
    localparam logic [11:0] CSR_MIE       = 12'h304;
    localparam logic [11:0] CSR_MTVEC     = 12'h305;
    localparam logic [11:0] CSR_MSTATUSH  = 12'h310;
    localparam logic [11:0] CSR_MSCRATCH  = 12'h340;
    localparam logic [11:0] CSR_MEPC      = 12'h341;
    localparam logic [11:0] CSR_MCAUSE    = 12'h342;
    localparam logic [11:0] CSR_MTVAL     = 12'h343;
    localparam logic [11:0] CSR_MIP       = 12'h344;
    localparam logic [11:0] CSR_MCYCLE    = 12'hB00;
    localparam logic [11:0] CSR_MINSTRET  = 12'hB02;
    localparam logic [11:0] CSR_MCYCLEH   = 12'hB80;
    localparam logic [11:0] CSR_MINSTRETH = 12'hB82;
    localparam logic [11:0] CSR_CYCLE     = 12'hC00;
    localparam logic [11:0] CSR_INSTRET   = 12'hC02;
    localparam logic [11:0] CSR_CYCLEH    = 12'hC80;
    localparam logic [11:0] CSR_INSTRETH  = 12'hC82;
    localparam logic [11:0] CSR_MVENDORID = 12'hF11;
    localparam logic [11:0] CSR_MARCHID   = 12'hF12;
    localparam logic [11:0] CSR_MIMPID    = 12'hF13;
    localparam logic [11:0] CSR_MHARTID   = 12'hF14;

    // --- Machine Cause Codes (mcause) ---
    localparam logic [31:0] MCAUSE_INSTR_MISALIGNED = 32'h0000_0000;
    localparam logic [31:0] MCAUSE_ILLEGAL_INSTR    = 32'h0000_0002;
    localparam logic [31:0] MCAUSE_BREAKPOINT       = 32'h0000_0003;
    localparam logic [31:0] MCAUSE_LOAD_MISALIGNED  = 32'h0000_0004;
    localparam logic [31:0] MCAUSE_STORE_MISALIGNED = 32'h0000_0006;
    localparam logic [31:0] MCAUSE_ECALL_M          = 32'h0000_000B;
    localparam logic [31:0] MCAUSE_IRQ_M_SOFT       = 32'h8000_0003;
    localparam logic [31:0] MCAUSE_IRQ_M_TIMER      = 32'h8000_0007;
    localparam logic [31:0] MCAUSE_IRQ_M_EXT        = 32'h8000_000B;

endpackage
