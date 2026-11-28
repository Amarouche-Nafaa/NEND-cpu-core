// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Valu_tb.h for the primary calling header

#ifndef VERILATED_VALU_TB___024ROOT_H_
#define VERILATED_VALU_TB___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Valu_tb__Syms;

class alignas(VL_CACHE_LINE_BYTES) Valu_tb___024root final : public VerilatedModule {
  public:

    // DESIGN SPECIFIC STATE
    CData/*3:0*/ alu_tb__DOT__alu_op_i;
    CData/*0:0*/ alu_tb__DOT__z_o;
    CData/*0:0*/ alu_tb__DOT__ovfl_o;
    CData/*0:0*/ alu_tb__DOT__carry_o;
    CData/*3:0*/ alu_tb__DOT__unnamedblk1__DOT__unnamedblk6__DOT__unnamedblk7__DOT__rand_op;
    CData/*0:0*/ __VstlFirstIteration;
    CData/*0:0*/ __VactContinue;
    IData/*31:0*/ alu_tb__DOT__src1_i;
    IData/*31:0*/ alu_tb__DOT__src2_i;
    IData/*31:0*/ alu_tb__DOT__res_o;
    IData/*31:0*/ alu_tb__DOT__total_tests;
    IData/*31:0*/ alu_tb__DOT__error_count;
    IData/*31:0*/ alu_tb__DOT__unnamedblk1__DOT__unnamedblk6__DOT__unnamedblk7__DOT__rand_a;
    IData/*31:0*/ alu_tb__DOT__unnamedblk1__DOT__unnamedblk6__DOT__unnamedblk7__DOT__rand_b;
    IData/*31:0*/ __VactIterCount;
    VlUnpacked<IData/*31:0*/, 10> alu_tb__DOT__unnamedblk1__DOT__corners;
    VlUnpacked<CData/*3:0*/, 10> alu_tb__DOT__unnamedblk1__DOT__all_ops;
    VlDelayScheduler __VdlySched;
    VlTriggerVec<1> __VstlTriggered;
    VlTriggerVec<1> __VactTriggered;
    VlTriggerVec<1> __VnbaTriggered;

    // INTERNAL VARIABLES
    Valu_tb__Syms* const vlSymsp;

    // CONSTRUCTORS
    Valu_tb___024root(Valu_tb__Syms* symsp, const char* v__name);
    ~Valu_tb___024root();
    VL_UNCOPYABLE(Valu_tb___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
