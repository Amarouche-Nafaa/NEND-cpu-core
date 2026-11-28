// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Valu_tb.h for the primary calling header

#include "Valu_tb__pch.h"
#include "Valu_tb__Syms.h"
#include "Valu_tb___024root.h"

VL_INLINE_OPT VlCoroutine Valu_tb___024root___eval_initial__TOP__Vtiming__0(Valu_tb___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Valu_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Valu_tb___024root___eval_initial__TOP__Vtiming__0\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Init
    IData/*31:0*/ alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__op_idx;
    alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__op_idx = 0;
    IData/*31:0*/ alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__i;
    alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__i = 0;
    IData/*31:0*/ alu_tb__DOT__unnamedblk1__DOT__unnamedblk5__DOT__sh;
    alu_tb__DOT__unnamedblk1__DOT__unnamedblk5__DOT__sh = 0;
    IData/*31:0*/ alu_tb__DOT__unnamedblk1__DOT__unnamedblk6__DOT__r;
    alu_tb__DOT__unnamedblk1__DOT__unnamedblk6__DOT__r = 0;
    CData/*3:0*/ __Vtask_alu_tb__DOT__check_alu__0__op;
    __Vtask_alu_tb__DOT__check_alu__0__op = 0;
    IData/*31:0*/ __Vtask_alu_tb__DOT__check_alu__0__a;
    __Vtask_alu_tb__DOT__check_alu__0__a = 0;
    IData/*31:0*/ __Vtask_alu_tb__DOT__check_alu__0__b;
    __Vtask_alu_tb__DOT__check_alu__0__b = 0;
    std::string __Vtask_alu_tb__DOT__check_alu__0__test_name;
    IData/*31:0*/ __Vtask_alu_tb__DOT__check_alu__0__exp_res;
    __Vtask_alu_tb__DOT__check_alu__0__exp_res = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__0__exp_z;
    __Vtask_alu_tb__DOT__check_alu__0__exp_z = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__0__exp_s;
    __Vtask_alu_tb__DOT__check_alu__0__exp_s = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl;
    __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__0__exp_carry;
    __Vtask_alu_tb__DOT__check_alu__0__exp_carry = 0;
    QData/*32:0*/ __Vtask_alu_tb__DOT__check_alu__0__temp_arith;
    __Vtask_alu_tb__DOT__check_alu__0__temp_arith = 0;
    CData/*4:0*/ __Vtask_alu_tb__DOT__check_alu__0__shamt;
    __Vtask_alu_tb__DOT__check_alu__0__shamt = 0;
    CData/*3:0*/ __Vtask_alu_tb__DOT__check_alu__1__op;
    __Vtask_alu_tb__DOT__check_alu__1__op = 0;
    IData/*31:0*/ __Vtask_alu_tb__DOT__check_alu__1__a;
    __Vtask_alu_tb__DOT__check_alu__1__a = 0;
    IData/*31:0*/ __Vtask_alu_tb__DOT__check_alu__1__b;
    __Vtask_alu_tb__DOT__check_alu__1__b = 0;
    std::string __Vtask_alu_tb__DOT__check_alu__1__test_name;
    IData/*31:0*/ __Vtask_alu_tb__DOT__check_alu__1__exp_res;
    __Vtask_alu_tb__DOT__check_alu__1__exp_res = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__1__exp_z;
    __Vtask_alu_tb__DOT__check_alu__1__exp_z = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__1__exp_s;
    __Vtask_alu_tb__DOT__check_alu__1__exp_s = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__1__exp_ovfl;
    __Vtask_alu_tb__DOT__check_alu__1__exp_ovfl = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__1__exp_carry;
    __Vtask_alu_tb__DOT__check_alu__1__exp_carry = 0;
    QData/*32:0*/ __Vtask_alu_tb__DOT__check_alu__1__temp_arith;
    __Vtask_alu_tb__DOT__check_alu__1__temp_arith = 0;
    CData/*4:0*/ __Vtask_alu_tb__DOT__check_alu__1__shamt;
    __Vtask_alu_tb__DOT__check_alu__1__shamt = 0;
    CData/*3:0*/ __Vtask_alu_tb__DOT__check_alu__2__op;
    __Vtask_alu_tb__DOT__check_alu__2__op = 0;
    IData/*31:0*/ __Vtask_alu_tb__DOT__check_alu__2__a;
    __Vtask_alu_tb__DOT__check_alu__2__a = 0;
    IData/*31:0*/ __Vtask_alu_tb__DOT__check_alu__2__b;
    __Vtask_alu_tb__DOT__check_alu__2__b = 0;
    std::string __Vtask_alu_tb__DOT__check_alu__2__test_name;
    IData/*31:0*/ __Vtask_alu_tb__DOT__check_alu__2__exp_res;
    __Vtask_alu_tb__DOT__check_alu__2__exp_res = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__2__exp_z;
    __Vtask_alu_tb__DOT__check_alu__2__exp_z = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__2__exp_s;
    __Vtask_alu_tb__DOT__check_alu__2__exp_s = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__2__exp_ovfl;
    __Vtask_alu_tb__DOT__check_alu__2__exp_ovfl = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__2__exp_carry;
    __Vtask_alu_tb__DOT__check_alu__2__exp_carry = 0;
    QData/*32:0*/ __Vtask_alu_tb__DOT__check_alu__2__temp_arith;
    __Vtask_alu_tb__DOT__check_alu__2__temp_arith = 0;
    CData/*4:0*/ __Vtask_alu_tb__DOT__check_alu__2__shamt;
    __Vtask_alu_tb__DOT__check_alu__2__shamt = 0;
    CData/*3:0*/ __Vtask_alu_tb__DOT__check_alu__3__op;
    __Vtask_alu_tb__DOT__check_alu__3__op = 0;
    IData/*31:0*/ __Vtask_alu_tb__DOT__check_alu__3__a;
    __Vtask_alu_tb__DOT__check_alu__3__a = 0;
    IData/*31:0*/ __Vtask_alu_tb__DOT__check_alu__3__b;
    __Vtask_alu_tb__DOT__check_alu__3__b = 0;
    std::string __Vtask_alu_tb__DOT__check_alu__3__test_name;
    IData/*31:0*/ __Vtask_alu_tb__DOT__check_alu__3__exp_res;
    __Vtask_alu_tb__DOT__check_alu__3__exp_res = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__3__exp_z;
    __Vtask_alu_tb__DOT__check_alu__3__exp_z = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__3__exp_s;
    __Vtask_alu_tb__DOT__check_alu__3__exp_s = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__3__exp_ovfl;
    __Vtask_alu_tb__DOT__check_alu__3__exp_ovfl = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__3__exp_carry;
    __Vtask_alu_tb__DOT__check_alu__3__exp_carry = 0;
    QData/*32:0*/ __Vtask_alu_tb__DOT__check_alu__3__temp_arith;
    __Vtask_alu_tb__DOT__check_alu__3__temp_arith = 0;
    CData/*4:0*/ __Vtask_alu_tb__DOT__check_alu__3__shamt;
    __Vtask_alu_tb__DOT__check_alu__3__shamt = 0;
    CData/*3:0*/ __Vtask_alu_tb__DOT__check_alu__4__op;
    __Vtask_alu_tb__DOT__check_alu__4__op = 0;
    IData/*31:0*/ __Vtask_alu_tb__DOT__check_alu__4__a;
    __Vtask_alu_tb__DOT__check_alu__4__a = 0;
    IData/*31:0*/ __Vtask_alu_tb__DOT__check_alu__4__b;
    __Vtask_alu_tb__DOT__check_alu__4__b = 0;
    std::string __Vtask_alu_tb__DOT__check_alu__4__test_name;
    IData/*31:0*/ __Vtask_alu_tb__DOT__check_alu__4__exp_res;
    __Vtask_alu_tb__DOT__check_alu__4__exp_res = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__4__exp_z;
    __Vtask_alu_tb__DOT__check_alu__4__exp_z = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__4__exp_s;
    __Vtask_alu_tb__DOT__check_alu__4__exp_s = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__4__exp_ovfl;
    __Vtask_alu_tb__DOT__check_alu__4__exp_ovfl = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__4__exp_carry;
    __Vtask_alu_tb__DOT__check_alu__4__exp_carry = 0;
    QData/*32:0*/ __Vtask_alu_tb__DOT__check_alu__4__temp_arith;
    __Vtask_alu_tb__DOT__check_alu__4__temp_arith = 0;
    CData/*4:0*/ __Vtask_alu_tb__DOT__check_alu__4__shamt;
    __Vtask_alu_tb__DOT__check_alu__4__shamt = 0;
    CData/*3:0*/ __Vtask_alu_tb__DOT__check_alu__5__op;
    __Vtask_alu_tb__DOT__check_alu__5__op = 0;
    IData/*31:0*/ __Vtask_alu_tb__DOT__check_alu__5__a;
    __Vtask_alu_tb__DOT__check_alu__5__a = 0;
    IData/*31:0*/ __Vtask_alu_tb__DOT__check_alu__5__b;
    __Vtask_alu_tb__DOT__check_alu__5__b = 0;
    std::string __Vtask_alu_tb__DOT__check_alu__5__test_name;
    IData/*31:0*/ __Vtask_alu_tb__DOT__check_alu__5__exp_res;
    __Vtask_alu_tb__DOT__check_alu__5__exp_res = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__5__exp_z;
    __Vtask_alu_tb__DOT__check_alu__5__exp_z = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__5__exp_s;
    __Vtask_alu_tb__DOT__check_alu__5__exp_s = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__5__exp_ovfl;
    __Vtask_alu_tb__DOT__check_alu__5__exp_ovfl = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__5__exp_carry;
    __Vtask_alu_tb__DOT__check_alu__5__exp_carry = 0;
    QData/*32:0*/ __Vtask_alu_tb__DOT__check_alu__5__temp_arith;
    __Vtask_alu_tb__DOT__check_alu__5__temp_arith = 0;
    CData/*4:0*/ __Vtask_alu_tb__DOT__check_alu__5__shamt;
    __Vtask_alu_tb__DOT__check_alu__5__shamt = 0;
    CData/*3:0*/ __Vtask_alu_tb__DOT__check_alu__6__op;
    __Vtask_alu_tb__DOT__check_alu__6__op = 0;
    IData/*31:0*/ __Vtask_alu_tb__DOT__check_alu__6__a;
    __Vtask_alu_tb__DOT__check_alu__6__a = 0;
    IData/*31:0*/ __Vtask_alu_tb__DOT__check_alu__6__b;
    __Vtask_alu_tb__DOT__check_alu__6__b = 0;
    std::string __Vtask_alu_tb__DOT__check_alu__6__test_name;
    IData/*31:0*/ __Vtask_alu_tb__DOT__check_alu__6__exp_res;
    __Vtask_alu_tb__DOT__check_alu__6__exp_res = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__6__exp_z;
    __Vtask_alu_tb__DOT__check_alu__6__exp_z = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__6__exp_s;
    __Vtask_alu_tb__DOT__check_alu__6__exp_s = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__6__exp_ovfl;
    __Vtask_alu_tb__DOT__check_alu__6__exp_ovfl = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__6__exp_carry;
    __Vtask_alu_tb__DOT__check_alu__6__exp_carry = 0;
    QData/*32:0*/ __Vtask_alu_tb__DOT__check_alu__6__temp_arith;
    __Vtask_alu_tb__DOT__check_alu__6__temp_arith = 0;
    CData/*4:0*/ __Vtask_alu_tb__DOT__check_alu__6__shamt;
    __Vtask_alu_tb__DOT__check_alu__6__shamt = 0;
    CData/*3:0*/ __Vtask_alu_tb__DOT__check_alu__7__op;
    __Vtask_alu_tb__DOT__check_alu__7__op = 0;
    IData/*31:0*/ __Vtask_alu_tb__DOT__check_alu__7__a;
    __Vtask_alu_tb__DOT__check_alu__7__a = 0;
    IData/*31:0*/ __Vtask_alu_tb__DOT__check_alu__7__b;
    __Vtask_alu_tb__DOT__check_alu__7__b = 0;
    std::string __Vtask_alu_tb__DOT__check_alu__7__test_name;
    IData/*31:0*/ __Vtask_alu_tb__DOT__check_alu__7__exp_res;
    __Vtask_alu_tb__DOT__check_alu__7__exp_res = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__7__exp_z;
    __Vtask_alu_tb__DOT__check_alu__7__exp_z = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__7__exp_s;
    __Vtask_alu_tb__DOT__check_alu__7__exp_s = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__7__exp_ovfl;
    __Vtask_alu_tb__DOT__check_alu__7__exp_ovfl = 0;
    CData/*0:0*/ __Vtask_alu_tb__DOT__check_alu__7__exp_carry;
    __Vtask_alu_tb__DOT__check_alu__7__exp_carry = 0;
    QData/*32:0*/ __Vtask_alu_tb__DOT__check_alu__7__temp_arith;
    __Vtask_alu_tb__DOT__check_alu__7__temp_arith = 0;
    CData/*4:0*/ __Vtask_alu_tb__DOT__check_alu__7__shamt;
    __Vtask_alu_tb__DOT__check_alu__7__shamt = 0;
    // Body
    vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__corners[0U] = 0U;
    vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__corners[1U] = 1U;
    vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__corners[2U] = 0xffffffffU;
    vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__corners[3U] = 0x7fffffffU;
    vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__corners[4U] = 0x80000000U;
    vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__corners[5U] = 0x80000001U;
    vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__corners[6U] = 0x55555555U;
    vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__corners[7U] = 0xaaaaaaaaU;
    vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__corners[8U] = 0x1fU;
    vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__corners[9U] = 0xffffffe0U;
    vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__all_ops[0U] = 0U;
    vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__all_ops[1U] = 1U;
    vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__all_ops[2U] = 2U;
    vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__all_ops[3U] = 3U;
    vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__all_ops[4U] = 4U;
    vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__all_ops[5U] = 5U;
    vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__all_ops[6U] = 6U;
    vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__all_ops[7U] = 7U;
    vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__all_ops[8U] = 8U;
    vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__all_ops[9U] = 9U;
    VL_WRITEF_NX("=========================================================\n Starting RV32I ALU Self-Checking Verification\n=========================================================\n",0);
    alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__op_idx = 0U;
    while (VL_GTES_III(32, 9U, alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__op_idx)) {
        alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__i = 0U;
        while (VL_GTES_III(32, 9U, alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__i)) {
            __Vtask_alu_tb__DOT__check_alu__0__test_name = 
                std::string{"Corner Matrix"};
            __Vtask_alu_tb__DOT__check_alu__0__b = 
                vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__corners
                [0U];
            __Vtask_alu_tb__DOT__check_alu__0__op = 
                ((9U >= (0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__op_idx))
                  ? vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__all_ops
                 [(0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__op_idx)]
                  : 0U);
            vlSelfRef.alu_tb__DOT__alu_op_i = __Vtask_alu_tb__DOT__check_alu__0__op;
            __Vtask_alu_tb__DOT__check_alu__0__a = 
                ((9U >= (0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__i))
                  ? vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__corners
                 [(0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__i)]
                  : 0U);
            vlSelfRef.alu_tb__DOT__src1_i = __Vtask_alu_tb__DOT__check_alu__0__a;
            vlSelfRef.alu_tb__DOT__src2_i = __Vtask_alu_tb__DOT__check_alu__0__b;
            co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                                 nullptr, 
                                                 "tests/alu_tb.sv", 
                                                 59);
            __Vtask_alu_tb__DOT__check_alu__0__exp_res = 0U;
            __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl = 0U;
            __Vtask_alu_tb__DOT__check_alu__0__exp_carry = 0U;
            __Vtask_alu_tb__DOT__check_alu__0__shamt 
                = (0x1fU & __Vtask_alu_tb__DOT__check_alu__0__b);
            if ((8U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                        ? __Vtask_alu_tb__DOT__check_alu__0__b
                        : ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                            ? __Vtask_alu_tb__DOT__check_alu__0__b
                            : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                                ? (__Vtask_alu_tb__DOT__check_alu__0__a 
                                   & __Vtask_alu_tb__DOT__check_alu__0__b)
                                : (__Vtask_alu_tb__DOT__check_alu__0__a 
                                   | __Vtask_alu_tb__DOT__check_alu__0__b))));
            } else if ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                        ? ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                            ? VL_SHIFTRS_III(32,32,5, __Vtask_alu_tb__DOT__check_alu__0__a, (IData)(__Vtask_alu_tb__DOT__check_alu__0__shamt))
                            : (__Vtask_alu_tb__DOT__check_alu__0__a 
                               >> (IData)(__Vtask_alu_tb__DOT__check_alu__0__shamt)))
                        : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                            ? (__Vtask_alu_tb__DOT__check_alu__0__a 
                               ^ __Vtask_alu_tb__DOT__check_alu__0__b)
                            : ((__Vtask_alu_tb__DOT__check_alu__0__a 
                                < __Vtask_alu_tb__DOT__check_alu__0__b)
                                ? 1U : 0U)));
            } else if ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                        ? (VL_LTS_III(32, __Vtask_alu_tb__DOT__check_alu__0__a, __Vtask_alu_tb__DOT__check_alu__0__b)
                            ? 1U : 0U) : (__Vtask_alu_tb__DOT__check_alu__0__a 
                                          << (IData)(__Vtask_alu_tb__DOT__check_alu__0__shamt)));
            } else if ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                    = (0x1ffffffffULL & (1ULL + ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__0__a)) 
                                                 + (QData)((IData)(
                                                                   (~ __Vtask_alu_tb__DOT__check_alu__0__b))))));
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = (IData)(__Vtask_alu_tb__DOT__check_alu__0__temp_arith);
                __Vtask_alu_tb__DOT__check_alu__0__exp_carry 
                    = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                                     >> 0x20U)));
                __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl 
                    = (((__Vtask_alu_tb__DOT__check_alu__0__a 
                         >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__0__b 
                                       >> 0x1fU)) & 
                       ((__Vtask_alu_tb__DOT__check_alu__0__exp_res 
                         >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__0__a 
                                       >> 0x1fU)));
            } else {
                __Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                    = (0x1ffffffffULL & ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__0__a)) 
                                         + (QData)((IData)(__Vtask_alu_tb__DOT__check_alu__0__b))));
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = (IData)(__Vtask_alu_tb__DOT__check_alu__0__temp_arith);
                __Vtask_alu_tb__DOT__check_alu__0__exp_carry 
                    = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                                     >> 0x20U)));
                __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl 
                    = (((__Vtask_alu_tb__DOT__check_alu__0__a 
                         >> 0x1fU) == (__Vtask_alu_tb__DOT__check_alu__0__b 
                                       >> 0x1fU)) & 
                       ((__Vtask_alu_tb__DOT__check_alu__0__exp_res 
                         >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__0__a 
                                       >> 0x1fU)));
            }
            __Vtask_alu_tb__DOT__check_alu__0__exp_z 
                = (0U == __Vtask_alu_tb__DOT__check_alu__0__exp_res);
            __Vtask_alu_tb__DOT__check_alu__0__exp_s 
                = (__Vtask_alu_tb__DOT__check_alu__0__exp_res 
                   >> 0x1fU);
            vlSelfRef.alu_tb__DOT__total_tests = ((IData)(1U) 
                                                  + vlSelfRef.alu_tb__DOT__total_tests);
            if (VL_UNLIKELY((((((vlSelfRef.alu_tb__DOT__res_o 
                                 != __Vtask_alu_tb__DOT__check_alu__0__exp_res) 
                                | ((IData)(vlSelfRef.alu_tb__DOT__z_o) 
                                   != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_z))) 
                               | ((vlSelfRef.alu_tb__DOT__res_o 
                                   >> 0x1fU) != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_s))) 
                              | ((IData)(vlSelfRef.alu_tb__DOT__ovfl_o) 
                                 != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_ovfl))) 
                             | ((IData)(vlSelfRef.alu_tb__DOT__carry_o) 
                                != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_carry))))) {
                VL_WRITEF_NX("[FAIL] Test #%0d (%@) | OP=%0# | A=0x%08x B=0x%08x\n       EXP: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n       GOT: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n",0,
                             32,vlSelfRef.alu_tb__DOT__total_tests,
                             -1,&(__Vtask_alu_tb__DOT__check_alu__0__test_name),
                             4,(IData)(__Vtask_alu_tb__DOT__check_alu__0__op),
                             32,__Vtask_alu_tb__DOT__check_alu__0__a,
                             32,__Vtask_alu_tb__DOT__check_alu__0__b,
                             32,__Vtask_alu_tb__DOT__check_alu__0__exp_res,
                             1,(IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_z),
                             1,__Vtask_alu_tb__DOT__check_alu__0__exp_s,
                             1,(IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_ovfl),
                             1,__Vtask_alu_tb__DOT__check_alu__0__exp_carry,
                             32,vlSelfRef.alu_tb__DOT__res_o,
                             1,(IData)(vlSelfRef.alu_tb__DOT__z_o),
                             1,(vlSelfRef.alu_tb__DOT__res_o 
                                >> 0x1fU),1,(IData)(vlSelfRef.alu_tb__DOT__ovfl_o),
                             1,vlSelfRef.alu_tb__DOT__carry_o);
                vlSelfRef.alu_tb__DOT__error_count 
                    = ((IData)(1U) + vlSelfRef.alu_tb__DOT__error_count);
            }
            __Vtask_alu_tb__DOT__check_alu__0__test_name = 
                std::string{"Corner Matrix"};
            __Vtask_alu_tb__DOT__check_alu__0__b = 
                vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__corners
                [1U];
            __Vtask_alu_tb__DOT__check_alu__0__op = 
                ((9U >= (0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__op_idx))
                  ? vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__all_ops
                 [(0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__op_idx)]
                  : 0U);
            vlSelfRef.alu_tb__DOT__alu_op_i = __Vtask_alu_tb__DOT__check_alu__0__op;
            __Vtask_alu_tb__DOT__check_alu__0__a = 
                ((9U >= (0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__i))
                  ? vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__corners
                 [(0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__i)]
                  : 0U);
            vlSelfRef.alu_tb__DOT__src1_i = __Vtask_alu_tb__DOT__check_alu__0__a;
            vlSelfRef.alu_tb__DOT__src2_i = __Vtask_alu_tb__DOT__check_alu__0__b;
            co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                                 nullptr, 
                                                 "tests/alu_tb.sv", 
                                                 59);
            __Vtask_alu_tb__DOT__check_alu__0__exp_res = 0U;
            __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl = 0U;
            __Vtask_alu_tb__DOT__check_alu__0__exp_carry = 0U;
            __Vtask_alu_tb__DOT__check_alu__0__shamt 
                = (0x1fU & __Vtask_alu_tb__DOT__check_alu__0__b);
            if ((8U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                        ? __Vtask_alu_tb__DOT__check_alu__0__b
                        : ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                            ? __Vtask_alu_tb__DOT__check_alu__0__b
                            : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                                ? (__Vtask_alu_tb__DOT__check_alu__0__a 
                                   & __Vtask_alu_tb__DOT__check_alu__0__b)
                                : (__Vtask_alu_tb__DOT__check_alu__0__a 
                                   | __Vtask_alu_tb__DOT__check_alu__0__b))));
            } else if ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                        ? ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                            ? VL_SHIFTRS_III(32,32,5, __Vtask_alu_tb__DOT__check_alu__0__a, (IData)(__Vtask_alu_tb__DOT__check_alu__0__shamt))
                            : (__Vtask_alu_tb__DOT__check_alu__0__a 
                               >> (IData)(__Vtask_alu_tb__DOT__check_alu__0__shamt)))
                        : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                            ? (__Vtask_alu_tb__DOT__check_alu__0__a 
                               ^ __Vtask_alu_tb__DOT__check_alu__0__b)
                            : ((__Vtask_alu_tb__DOT__check_alu__0__a 
                                < __Vtask_alu_tb__DOT__check_alu__0__b)
                                ? 1U : 0U)));
            } else if ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                        ? (VL_LTS_III(32, __Vtask_alu_tb__DOT__check_alu__0__a, __Vtask_alu_tb__DOT__check_alu__0__b)
                            ? 1U : 0U) : (__Vtask_alu_tb__DOT__check_alu__0__a 
                                          << (IData)(__Vtask_alu_tb__DOT__check_alu__0__shamt)));
            } else if ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                    = (0x1ffffffffULL & (1ULL + ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__0__a)) 
                                                 + (QData)((IData)(
                                                                   (~ __Vtask_alu_tb__DOT__check_alu__0__b))))));
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = (IData)(__Vtask_alu_tb__DOT__check_alu__0__temp_arith);
                __Vtask_alu_tb__DOT__check_alu__0__exp_carry 
                    = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                                     >> 0x20U)));
                __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl 
                    = (((__Vtask_alu_tb__DOT__check_alu__0__a 
                         >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__0__b 
                                       >> 0x1fU)) & 
                       ((__Vtask_alu_tb__DOT__check_alu__0__exp_res 
                         >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__0__a 
                                       >> 0x1fU)));
            } else {
                __Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                    = (0x1ffffffffULL & ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__0__a)) 
                                         + (QData)((IData)(__Vtask_alu_tb__DOT__check_alu__0__b))));
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = (IData)(__Vtask_alu_tb__DOT__check_alu__0__temp_arith);
                __Vtask_alu_tb__DOT__check_alu__0__exp_carry 
                    = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                                     >> 0x20U)));
                __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl 
                    = (((__Vtask_alu_tb__DOT__check_alu__0__a 
                         >> 0x1fU) == (__Vtask_alu_tb__DOT__check_alu__0__b 
                                       >> 0x1fU)) & 
                       ((__Vtask_alu_tb__DOT__check_alu__0__exp_res 
                         >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__0__a 
                                       >> 0x1fU)));
            }
            __Vtask_alu_tb__DOT__check_alu__0__exp_z 
                = (0U == __Vtask_alu_tb__DOT__check_alu__0__exp_res);
            __Vtask_alu_tb__DOT__check_alu__0__exp_s 
                = (__Vtask_alu_tb__DOT__check_alu__0__exp_res 
                   >> 0x1fU);
            vlSelfRef.alu_tb__DOT__total_tests = ((IData)(1U) 
                                                  + vlSelfRef.alu_tb__DOT__total_tests);
            if (VL_UNLIKELY((((((vlSelfRef.alu_tb__DOT__res_o 
                                 != __Vtask_alu_tb__DOT__check_alu__0__exp_res) 
                                | ((IData)(vlSelfRef.alu_tb__DOT__z_o) 
                                   != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_z))) 
                               | ((vlSelfRef.alu_tb__DOT__res_o 
                                   >> 0x1fU) != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_s))) 
                              | ((IData)(vlSelfRef.alu_tb__DOT__ovfl_o) 
                                 != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_ovfl))) 
                             | ((IData)(vlSelfRef.alu_tb__DOT__carry_o) 
                                != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_carry))))) {
                VL_WRITEF_NX("[FAIL] Test #%0d (%@) | OP=%0# | A=0x%08x B=0x%08x\n       EXP: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n       GOT: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n",0,
                             32,vlSelfRef.alu_tb__DOT__total_tests,
                             -1,&(__Vtask_alu_tb__DOT__check_alu__0__test_name),
                             4,(IData)(__Vtask_alu_tb__DOT__check_alu__0__op),
                             32,__Vtask_alu_tb__DOT__check_alu__0__a,
                             32,__Vtask_alu_tb__DOT__check_alu__0__b,
                             32,__Vtask_alu_tb__DOT__check_alu__0__exp_res,
                             1,(IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_z),
                             1,__Vtask_alu_tb__DOT__check_alu__0__exp_s,
                             1,(IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_ovfl),
                             1,__Vtask_alu_tb__DOT__check_alu__0__exp_carry,
                             32,vlSelfRef.alu_tb__DOT__res_o,
                             1,(IData)(vlSelfRef.alu_tb__DOT__z_o),
                             1,(vlSelfRef.alu_tb__DOT__res_o 
                                >> 0x1fU),1,(IData)(vlSelfRef.alu_tb__DOT__ovfl_o),
                             1,vlSelfRef.alu_tb__DOT__carry_o);
                vlSelfRef.alu_tb__DOT__error_count 
                    = ((IData)(1U) + vlSelfRef.alu_tb__DOT__error_count);
            }
            __Vtask_alu_tb__DOT__check_alu__0__test_name = 
                std::string{"Corner Matrix"};
            __Vtask_alu_tb__DOT__check_alu__0__b = 
                vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__corners
                [2U];
            __Vtask_alu_tb__DOT__check_alu__0__op = 
                ((9U >= (0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__op_idx))
                  ? vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__all_ops
                 [(0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__op_idx)]
                  : 0U);
            vlSelfRef.alu_tb__DOT__alu_op_i = __Vtask_alu_tb__DOT__check_alu__0__op;
            __Vtask_alu_tb__DOT__check_alu__0__a = 
                ((9U >= (0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__i))
                  ? vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__corners
                 [(0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__i)]
                  : 0U);
            vlSelfRef.alu_tb__DOT__src1_i = __Vtask_alu_tb__DOT__check_alu__0__a;
            vlSelfRef.alu_tb__DOT__src2_i = __Vtask_alu_tb__DOT__check_alu__0__b;
            co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                                 nullptr, 
                                                 "tests/alu_tb.sv", 
                                                 59);
            __Vtask_alu_tb__DOT__check_alu__0__exp_res = 0U;
            __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl = 0U;
            __Vtask_alu_tb__DOT__check_alu__0__exp_carry = 0U;
            __Vtask_alu_tb__DOT__check_alu__0__shamt 
                = (0x1fU & __Vtask_alu_tb__DOT__check_alu__0__b);
            if ((8U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                        ? __Vtask_alu_tb__DOT__check_alu__0__b
                        : ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                            ? __Vtask_alu_tb__DOT__check_alu__0__b
                            : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                                ? (__Vtask_alu_tb__DOT__check_alu__0__a 
                                   & __Vtask_alu_tb__DOT__check_alu__0__b)
                                : (__Vtask_alu_tb__DOT__check_alu__0__a 
                                   | __Vtask_alu_tb__DOT__check_alu__0__b))));
            } else if ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                        ? ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                            ? VL_SHIFTRS_III(32,32,5, __Vtask_alu_tb__DOT__check_alu__0__a, (IData)(__Vtask_alu_tb__DOT__check_alu__0__shamt))
                            : (__Vtask_alu_tb__DOT__check_alu__0__a 
                               >> (IData)(__Vtask_alu_tb__DOT__check_alu__0__shamt)))
                        : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                            ? (__Vtask_alu_tb__DOT__check_alu__0__a 
                               ^ __Vtask_alu_tb__DOT__check_alu__0__b)
                            : ((__Vtask_alu_tb__DOT__check_alu__0__a 
                                < __Vtask_alu_tb__DOT__check_alu__0__b)
                                ? 1U : 0U)));
            } else if ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                        ? (VL_LTS_III(32, __Vtask_alu_tb__DOT__check_alu__0__a, __Vtask_alu_tb__DOT__check_alu__0__b)
                            ? 1U : 0U) : (__Vtask_alu_tb__DOT__check_alu__0__a 
                                          << (IData)(__Vtask_alu_tb__DOT__check_alu__0__shamt)));
            } else if ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                    = (0x1ffffffffULL & (1ULL + ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__0__a)) 
                                                 + (QData)((IData)(
                                                                   (~ __Vtask_alu_tb__DOT__check_alu__0__b))))));
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = (IData)(__Vtask_alu_tb__DOT__check_alu__0__temp_arith);
                __Vtask_alu_tb__DOT__check_alu__0__exp_carry 
                    = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                                     >> 0x20U)));
                __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl 
                    = (((__Vtask_alu_tb__DOT__check_alu__0__a 
                         >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__0__b 
                                       >> 0x1fU)) & 
                       ((__Vtask_alu_tb__DOT__check_alu__0__exp_res 
                         >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__0__a 
                                       >> 0x1fU)));
            } else {
                __Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                    = (0x1ffffffffULL & ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__0__a)) 
                                         + (QData)((IData)(__Vtask_alu_tb__DOT__check_alu__0__b))));
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = (IData)(__Vtask_alu_tb__DOT__check_alu__0__temp_arith);
                __Vtask_alu_tb__DOT__check_alu__0__exp_carry 
                    = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                                     >> 0x20U)));
                __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl 
                    = (((__Vtask_alu_tb__DOT__check_alu__0__a 
                         >> 0x1fU) == (__Vtask_alu_tb__DOT__check_alu__0__b 
                                       >> 0x1fU)) & 
                       ((__Vtask_alu_tb__DOT__check_alu__0__exp_res 
                         >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__0__a 
                                       >> 0x1fU)));
            }
            __Vtask_alu_tb__DOT__check_alu__0__exp_z 
                = (0U == __Vtask_alu_tb__DOT__check_alu__0__exp_res);
            __Vtask_alu_tb__DOT__check_alu__0__exp_s 
                = (__Vtask_alu_tb__DOT__check_alu__0__exp_res 
                   >> 0x1fU);
            vlSelfRef.alu_tb__DOT__total_tests = ((IData)(1U) 
                                                  + vlSelfRef.alu_tb__DOT__total_tests);
            if (VL_UNLIKELY((((((vlSelfRef.alu_tb__DOT__res_o 
                                 != __Vtask_alu_tb__DOT__check_alu__0__exp_res) 
                                | ((IData)(vlSelfRef.alu_tb__DOT__z_o) 
                                   != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_z))) 
                               | ((vlSelfRef.alu_tb__DOT__res_o 
                                   >> 0x1fU) != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_s))) 
                              | ((IData)(vlSelfRef.alu_tb__DOT__ovfl_o) 
                                 != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_ovfl))) 
                             | ((IData)(vlSelfRef.alu_tb__DOT__carry_o) 
                                != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_carry))))) {
                VL_WRITEF_NX("[FAIL] Test #%0d (%@) | OP=%0# | A=0x%08x B=0x%08x\n       EXP: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n       GOT: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n",0,
                             32,vlSelfRef.alu_tb__DOT__total_tests,
                             -1,&(__Vtask_alu_tb__DOT__check_alu__0__test_name),
                             4,(IData)(__Vtask_alu_tb__DOT__check_alu__0__op),
                             32,__Vtask_alu_tb__DOT__check_alu__0__a,
                             32,__Vtask_alu_tb__DOT__check_alu__0__b,
                             32,__Vtask_alu_tb__DOT__check_alu__0__exp_res,
                             1,(IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_z),
                             1,__Vtask_alu_tb__DOT__check_alu__0__exp_s,
                             1,(IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_ovfl),
                             1,__Vtask_alu_tb__DOT__check_alu__0__exp_carry,
                             32,vlSelfRef.alu_tb__DOT__res_o,
                             1,(IData)(vlSelfRef.alu_tb__DOT__z_o),
                             1,(vlSelfRef.alu_tb__DOT__res_o 
                                >> 0x1fU),1,(IData)(vlSelfRef.alu_tb__DOT__ovfl_o),
                             1,vlSelfRef.alu_tb__DOT__carry_o);
                vlSelfRef.alu_tb__DOT__error_count 
                    = ((IData)(1U) + vlSelfRef.alu_tb__DOT__error_count);
            }
            __Vtask_alu_tb__DOT__check_alu__0__test_name = 
                std::string{"Corner Matrix"};
            __Vtask_alu_tb__DOT__check_alu__0__b = 
                vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__corners
                [3U];
            __Vtask_alu_tb__DOT__check_alu__0__op = 
                ((9U >= (0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__op_idx))
                  ? vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__all_ops
                 [(0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__op_idx)]
                  : 0U);
            vlSelfRef.alu_tb__DOT__alu_op_i = __Vtask_alu_tb__DOT__check_alu__0__op;
            __Vtask_alu_tb__DOT__check_alu__0__a = 
                ((9U >= (0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__i))
                  ? vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__corners
                 [(0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__i)]
                  : 0U);
            vlSelfRef.alu_tb__DOT__src1_i = __Vtask_alu_tb__DOT__check_alu__0__a;
            vlSelfRef.alu_tb__DOT__src2_i = __Vtask_alu_tb__DOT__check_alu__0__b;
            co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                                 nullptr, 
                                                 "tests/alu_tb.sv", 
                                                 59);
            __Vtask_alu_tb__DOT__check_alu__0__exp_res = 0U;
            __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl = 0U;
            __Vtask_alu_tb__DOT__check_alu__0__exp_carry = 0U;
            __Vtask_alu_tb__DOT__check_alu__0__shamt 
                = (0x1fU & __Vtask_alu_tb__DOT__check_alu__0__b);
            if ((8U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                        ? __Vtask_alu_tb__DOT__check_alu__0__b
                        : ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                            ? __Vtask_alu_tb__DOT__check_alu__0__b
                            : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                                ? (__Vtask_alu_tb__DOT__check_alu__0__a 
                                   & __Vtask_alu_tb__DOT__check_alu__0__b)
                                : (__Vtask_alu_tb__DOT__check_alu__0__a 
                                   | __Vtask_alu_tb__DOT__check_alu__0__b))));
            } else if ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                        ? ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                            ? VL_SHIFTRS_III(32,32,5, __Vtask_alu_tb__DOT__check_alu__0__a, (IData)(__Vtask_alu_tb__DOT__check_alu__0__shamt))
                            : (__Vtask_alu_tb__DOT__check_alu__0__a 
                               >> (IData)(__Vtask_alu_tb__DOT__check_alu__0__shamt)))
                        : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                            ? (__Vtask_alu_tb__DOT__check_alu__0__a 
                               ^ __Vtask_alu_tb__DOT__check_alu__0__b)
                            : ((__Vtask_alu_tb__DOT__check_alu__0__a 
                                < __Vtask_alu_tb__DOT__check_alu__0__b)
                                ? 1U : 0U)));
            } else if ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                        ? (VL_LTS_III(32, __Vtask_alu_tb__DOT__check_alu__0__a, __Vtask_alu_tb__DOT__check_alu__0__b)
                            ? 1U : 0U) : (__Vtask_alu_tb__DOT__check_alu__0__a 
                                          << (IData)(__Vtask_alu_tb__DOT__check_alu__0__shamt)));
            } else if ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                    = (0x1ffffffffULL & (1ULL + ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__0__a)) 
                                                 + (QData)((IData)(
                                                                   (~ __Vtask_alu_tb__DOT__check_alu__0__b))))));
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = (IData)(__Vtask_alu_tb__DOT__check_alu__0__temp_arith);
                __Vtask_alu_tb__DOT__check_alu__0__exp_carry 
                    = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                                     >> 0x20U)));
                __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl 
                    = (((__Vtask_alu_tb__DOT__check_alu__0__a 
                         >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__0__b 
                                       >> 0x1fU)) & 
                       ((__Vtask_alu_tb__DOT__check_alu__0__exp_res 
                         >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__0__a 
                                       >> 0x1fU)));
            } else {
                __Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                    = (0x1ffffffffULL & ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__0__a)) 
                                         + (QData)((IData)(__Vtask_alu_tb__DOT__check_alu__0__b))));
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = (IData)(__Vtask_alu_tb__DOT__check_alu__0__temp_arith);
                __Vtask_alu_tb__DOT__check_alu__0__exp_carry 
                    = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                                     >> 0x20U)));
                __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl 
                    = (((__Vtask_alu_tb__DOT__check_alu__0__a 
                         >> 0x1fU) == (__Vtask_alu_tb__DOT__check_alu__0__b 
                                       >> 0x1fU)) & 
                       ((__Vtask_alu_tb__DOT__check_alu__0__exp_res 
                         >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__0__a 
                                       >> 0x1fU)));
            }
            __Vtask_alu_tb__DOT__check_alu__0__exp_z 
                = (0U == __Vtask_alu_tb__DOT__check_alu__0__exp_res);
            __Vtask_alu_tb__DOT__check_alu__0__exp_s 
                = (__Vtask_alu_tb__DOT__check_alu__0__exp_res 
                   >> 0x1fU);
            vlSelfRef.alu_tb__DOT__total_tests = ((IData)(1U) 
                                                  + vlSelfRef.alu_tb__DOT__total_tests);
            if (VL_UNLIKELY((((((vlSelfRef.alu_tb__DOT__res_o 
                                 != __Vtask_alu_tb__DOT__check_alu__0__exp_res) 
                                | ((IData)(vlSelfRef.alu_tb__DOT__z_o) 
                                   != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_z))) 
                               | ((vlSelfRef.alu_tb__DOT__res_o 
                                   >> 0x1fU) != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_s))) 
                              | ((IData)(vlSelfRef.alu_tb__DOT__ovfl_o) 
                                 != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_ovfl))) 
                             | ((IData)(vlSelfRef.alu_tb__DOT__carry_o) 
                                != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_carry))))) {
                VL_WRITEF_NX("[FAIL] Test #%0d (%@) | OP=%0# | A=0x%08x B=0x%08x\n       EXP: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n       GOT: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n",0,
                             32,vlSelfRef.alu_tb__DOT__total_tests,
                             -1,&(__Vtask_alu_tb__DOT__check_alu__0__test_name),
                             4,(IData)(__Vtask_alu_tb__DOT__check_alu__0__op),
                             32,__Vtask_alu_tb__DOT__check_alu__0__a,
                             32,__Vtask_alu_tb__DOT__check_alu__0__b,
                             32,__Vtask_alu_tb__DOT__check_alu__0__exp_res,
                             1,(IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_z),
                             1,__Vtask_alu_tb__DOT__check_alu__0__exp_s,
                             1,(IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_ovfl),
                             1,__Vtask_alu_tb__DOT__check_alu__0__exp_carry,
                             32,vlSelfRef.alu_tb__DOT__res_o,
                             1,(IData)(vlSelfRef.alu_tb__DOT__z_o),
                             1,(vlSelfRef.alu_tb__DOT__res_o 
                                >> 0x1fU),1,(IData)(vlSelfRef.alu_tb__DOT__ovfl_o),
                             1,vlSelfRef.alu_tb__DOT__carry_o);
                vlSelfRef.alu_tb__DOT__error_count 
                    = ((IData)(1U) + vlSelfRef.alu_tb__DOT__error_count);
            }
            __Vtask_alu_tb__DOT__check_alu__0__test_name = 
                std::string{"Corner Matrix"};
            __Vtask_alu_tb__DOT__check_alu__0__b = 
                vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__corners
                [4U];
            __Vtask_alu_tb__DOT__check_alu__0__op = 
                ((9U >= (0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__op_idx))
                  ? vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__all_ops
                 [(0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__op_idx)]
                  : 0U);
            vlSelfRef.alu_tb__DOT__alu_op_i = __Vtask_alu_tb__DOT__check_alu__0__op;
            __Vtask_alu_tb__DOT__check_alu__0__a = 
                ((9U >= (0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__i))
                  ? vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__corners
                 [(0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__i)]
                  : 0U);
            vlSelfRef.alu_tb__DOT__src1_i = __Vtask_alu_tb__DOT__check_alu__0__a;
            vlSelfRef.alu_tb__DOT__src2_i = __Vtask_alu_tb__DOT__check_alu__0__b;
            co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                                 nullptr, 
                                                 "tests/alu_tb.sv", 
                                                 59);
            __Vtask_alu_tb__DOT__check_alu__0__exp_res = 0U;
            __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl = 0U;
            __Vtask_alu_tb__DOT__check_alu__0__exp_carry = 0U;
            __Vtask_alu_tb__DOT__check_alu__0__shamt 
                = (0x1fU & __Vtask_alu_tb__DOT__check_alu__0__b);
            if ((8U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                        ? __Vtask_alu_tb__DOT__check_alu__0__b
                        : ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                            ? __Vtask_alu_tb__DOT__check_alu__0__b
                            : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                                ? (__Vtask_alu_tb__DOT__check_alu__0__a 
                                   & __Vtask_alu_tb__DOT__check_alu__0__b)
                                : (__Vtask_alu_tb__DOT__check_alu__0__a 
                                   | __Vtask_alu_tb__DOT__check_alu__0__b))));
            } else if ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                        ? ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                            ? VL_SHIFTRS_III(32,32,5, __Vtask_alu_tb__DOT__check_alu__0__a, (IData)(__Vtask_alu_tb__DOT__check_alu__0__shamt))
                            : (__Vtask_alu_tb__DOT__check_alu__0__a 
                               >> (IData)(__Vtask_alu_tb__DOT__check_alu__0__shamt)))
                        : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                            ? (__Vtask_alu_tb__DOT__check_alu__0__a 
                               ^ __Vtask_alu_tb__DOT__check_alu__0__b)
                            : ((__Vtask_alu_tb__DOT__check_alu__0__a 
                                < __Vtask_alu_tb__DOT__check_alu__0__b)
                                ? 1U : 0U)));
            } else if ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                        ? (VL_LTS_III(32, __Vtask_alu_tb__DOT__check_alu__0__a, __Vtask_alu_tb__DOT__check_alu__0__b)
                            ? 1U : 0U) : (__Vtask_alu_tb__DOT__check_alu__0__a 
                                          << (IData)(__Vtask_alu_tb__DOT__check_alu__0__shamt)));
            } else if ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                    = (0x1ffffffffULL & (1ULL + ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__0__a)) 
                                                 + (QData)((IData)(
                                                                   (~ __Vtask_alu_tb__DOT__check_alu__0__b))))));
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = (IData)(__Vtask_alu_tb__DOT__check_alu__0__temp_arith);
                __Vtask_alu_tb__DOT__check_alu__0__exp_carry 
                    = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                                     >> 0x20U)));
                __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl 
                    = (((__Vtask_alu_tb__DOT__check_alu__0__a 
                         >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__0__b 
                                       >> 0x1fU)) & 
                       ((__Vtask_alu_tb__DOT__check_alu__0__exp_res 
                         >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__0__a 
                                       >> 0x1fU)));
            } else {
                __Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                    = (0x1ffffffffULL & ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__0__a)) 
                                         + (QData)((IData)(__Vtask_alu_tb__DOT__check_alu__0__b))));
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = (IData)(__Vtask_alu_tb__DOT__check_alu__0__temp_arith);
                __Vtask_alu_tb__DOT__check_alu__0__exp_carry 
                    = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                                     >> 0x20U)));
                __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl 
                    = (((__Vtask_alu_tb__DOT__check_alu__0__a 
                         >> 0x1fU) == (__Vtask_alu_tb__DOT__check_alu__0__b 
                                       >> 0x1fU)) & 
                       ((__Vtask_alu_tb__DOT__check_alu__0__exp_res 
                         >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__0__a 
                                       >> 0x1fU)));
            }
            __Vtask_alu_tb__DOT__check_alu__0__exp_z 
                = (0U == __Vtask_alu_tb__DOT__check_alu__0__exp_res);
            __Vtask_alu_tb__DOT__check_alu__0__exp_s 
                = (__Vtask_alu_tb__DOT__check_alu__0__exp_res 
                   >> 0x1fU);
            vlSelfRef.alu_tb__DOT__total_tests = ((IData)(1U) 
                                                  + vlSelfRef.alu_tb__DOT__total_tests);
            if (VL_UNLIKELY((((((vlSelfRef.alu_tb__DOT__res_o 
                                 != __Vtask_alu_tb__DOT__check_alu__0__exp_res) 
                                | ((IData)(vlSelfRef.alu_tb__DOT__z_o) 
                                   != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_z))) 
                               | ((vlSelfRef.alu_tb__DOT__res_o 
                                   >> 0x1fU) != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_s))) 
                              | ((IData)(vlSelfRef.alu_tb__DOT__ovfl_o) 
                                 != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_ovfl))) 
                             | ((IData)(vlSelfRef.alu_tb__DOT__carry_o) 
                                != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_carry))))) {
                VL_WRITEF_NX("[FAIL] Test #%0d (%@) | OP=%0# | A=0x%08x B=0x%08x\n       EXP: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n       GOT: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n",0,
                             32,vlSelfRef.alu_tb__DOT__total_tests,
                             -1,&(__Vtask_alu_tb__DOT__check_alu__0__test_name),
                             4,(IData)(__Vtask_alu_tb__DOT__check_alu__0__op),
                             32,__Vtask_alu_tb__DOT__check_alu__0__a,
                             32,__Vtask_alu_tb__DOT__check_alu__0__b,
                             32,__Vtask_alu_tb__DOT__check_alu__0__exp_res,
                             1,(IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_z),
                             1,__Vtask_alu_tb__DOT__check_alu__0__exp_s,
                             1,(IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_ovfl),
                             1,__Vtask_alu_tb__DOT__check_alu__0__exp_carry,
                             32,vlSelfRef.alu_tb__DOT__res_o,
                             1,(IData)(vlSelfRef.alu_tb__DOT__z_o),
                             1,(vlSelfRef.alu_tb__DOT__res_o 
                                >> 0x1fU),1,(IData)(vlSelfRef.alu_tb__DOT__ovfl_o),
                             1,vlSelfRef.alu_tb__DOT__carry_o);
                vlSelfRef.alu_tb__DOT__error_count 
                    = ((IData)(1U) + vlSelfRef.alu_tb__DOT__error_count);
            }
            __Vtask_alu_tb__DOT__check_alu__0__test_name = 
                std::string{"Corner Matrix"};
            __Vtask_alu_tb__DOT__check_alu__0__b = 
                vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__corners
                [5U];
            __Vtask_alu_tb__DOT__check_alu__0__op = 
                ((9U >= (0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__op_idx))
                  ? vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__all_ops
                 [(0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__op_idx)]
                  : 0U);
            vlSelfRef.alu_tb__DOT__alu_op_i = __Vtask_alu_tb__DOT__check_alu__0__op;
            __Vtask_alu_tb__DOT__check_alu__0__a = 
                ((9U >= (0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__i))
                  ? vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__corners
                 [(0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__i)]
                  : 0U);
            vlSelfRef.alu_tb__DOT__src1_i = __Vtask_alu_tb__DOT__check_alu__0__a;
            vlSelfRef.alu_tb__DOT__src2_i = __Vtask_alu_tb__DOT__check_alu__0__b;
            co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                                 nullptr, 
                                                 "tests/alu_tb.sv", 
                                                 59);
            __Vtask_alu_tb__DOT__check_alu__0__exp_res = 0U;
            __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl = 0U;
            __Vtask_alu_tb__DOT__check_alu__0__exp_carry = 0U;
            __Vtask_alu_tb__DOT__check_alu__0__shamt 
                = (0x1fU & __Vtask_alu_tb__DOT__check_alu__0__b);
            if ((8U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                        ? __Vtask_alu_tb__DOT__check_alu__0__b
                        : ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                            ? __Vtask_alu_tb__DOT__check_alu__0__b
                            : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                                ? (__Vtask_alu_tb__DOT__check_alu__0__a 
                                   & __Vtask_alu_tb__DOT__check_alu__0__b)
                                : (__Vtask_alu_tb__DOT__check_alu__0__a 
                                   | __Vtask_alu_tb__DOT__check_alu__0__b))));
            } else if ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                        ? ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                            ? VL_SHIFTRS_III(32,32,5, __Vtask_alu_tb__DOT__check_alu__0__a, (IData)(__Vtask_alu_tb__DOT__check_alu__0__shamt))
                            : (__Vtask_alu_tb__DOT__check_alu__0__a 
                               >> (IData)(__Vtask_alu_tb__DOT__check_alu__0__shamt)))
                        : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                            ? (__Vtask_alu_tb__DOT__check_alu__0__a 
                               ^ __Vtask_alu_tb__DOT__check_alu__0__b)
                            : ((__Vtask_alu_tb__DOT__check_alu__0__a 
                                < __Vtask_alu_tb__DOT__check_alu__0__b)
                                ? 1U : 0U)));
            } else if ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                        ? (VL_LTS_III(32, __Vtask_alu_tb__DOT__check_alu__0__a, __Vtask_alu_tb__DOT__check_alu__0__b)
                            ? 1U : 0U) : (__Vtask_alu_tb__DOT__check_alu__0__a 
                                          << (IData)(__Vtask_alu_tb__DOT__check_alu__0__shamt)));
            } else if ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                    = (0x1ffffffffULL & (1ULL + ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__0__a)) 
                                                 + (QData)((IData)(
                                                                   (~ __Vtask_alu_tb__DOT__check_alu__0__b))))));
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = (IData)(__Vtask_alu_tb__DOT__check_alu__0__temp_arith);
                __Vtask_alu_tb__DOT__check_alu__0__exp_carry 
                    = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                                     >> 0x20U)));
                __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl 
                    = (((__Vtask_alu_tb__DOT__check_alu__0__a 
                         >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__0__b 
                                       >> 0x1fU)) & 
                       ((__Vtask_alu_tb__DOT__check_alu__0__exp_res 
                         >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__0__a 
                                       >> 0x1fU)));
            } else {
                __Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                    = (0x1ffffffffULL & ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__0__a)) 
                                         + (QData)((IData)(__Vtask_alu_tb__DOT__check_alu__0__b))));
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = (IData)(__Vtask_alu_tb__DOT__check_alu__0__temp_arith);
                __Vtask_alu_tb__DOT__check_alu__0__exp_carry 
                    = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                                     >> 0x20U)));
                __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl 
                    = (((__Vtask_alu_tb__DOT__check_alu__0__a 
                         >> 0x1fU) == (__Vtask_alu_tb__DOT__check_alu__0__b 
                                       >> 0x1fU)) & 
                       ((__Vtask_alu_tb__DOT__check_alu__0__exp_res 
                         >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__0__a 
                                       >> 0x1fU)));
            }
            __Vtask_alu_tb__DOT__check_alu__0__exp_z 
                = (0U == __Vtask_alu_tb__DOT__check_alu__0__exp_res);
            __Vtask_alu_tb__DOT__check_alu__0__exp_s 
                = (__Vtask_alu_tb__DOT__check_alu__0__exp_res 
                   >> 0x1fU);
            vlSelfRef.alu_tb__DOT__total_tests = ((IData)(1U) 
                                                  + vlSelfRef.alu_tb__DOT__total_tests);
            if (VL_UNLIKELY((((((vlSelfRef.alu_tb__DOT__res_o 
                                 != __Vtask_alu_tb__DOT__check_alu__0__exp_res) 
                                | ((IData)(vlSelfRef.alu_tb__DOT__z_o) 
                                   != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_z))) 
                               | ((vlSelfRef.alu_tb__DOT__res_o 
                                   >> 0x1fU) != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_s))) 
                              | ((IData)(vlSelfRef.alu_tb__DOT__ovfl_o) 
                                 != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_ovfl))) 
                             | ((IData)(vlSelfRef.alu_tb__DOT__carry_o) 
                                != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_carry))))) {
                VL_WRITEF_NX("[FAIL] Test #%0d (%@) | OP=%0# | A=0x%08x B=0x%08x\n       EXP: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n       GOT: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n",0,
                             32,vlSelfRef.alu_tb__DOT__total_tests,
                             -1,&(__Vtask_alu_tb__DOT__check_alu__0__test_name),
                             4,(IData)(__Vtask_alu_tb__DOT__check_alu__0__op),
                             32,__Vtask_alu_tb__DOT__check_alu__0__a,
                             32,__Vtask_alu_tb__DOT__check_alu__0__b,
                             32,__Vtask_alu_tb__DOT__check_alu__0__exp_res,
                             1,(IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_z),
                             1,__Vtask_alu_tb__DOT__check_alu__0__exp_s,
                             1,(IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_ovfl),
                             1,__Vtask_alu_tb__DOT__check_alu__0__exp_carry,
                             32,vlSelfRef.alu_tb__DOT__res_o,
                             1,(IData)(vlSelfRef.alu_tb__DOT__z_o),
                             1,(vlSelfRef.alu_tb__DOT__res_o 
                                >> 0x1fU),1,(IData)(vlSelfRef.alu_tb__DOT__ovfl_o),
                             1,vlSelfRef.alu_tb__DOT__carry_o);
                vlSelfRef.alu_tb__DOT__error_count 
                    = ((IData)(1U) + vlSelfRef.alu_tb__DOT__error_count);
            }
            __Vtask_alu_tb__DOT__check_alu__0__test_name = 
                std::string{"Corner Matrix"};
            __Vtask_alu_tb__DOT__check_alu__0__b = 
                vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__corners
                [6U];
            __Vtask_alu_tb__DOT__check_alu__0__op = 
                ((9U >= (0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__op_idx))
                  ? vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__all_ops
                 [(0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__op_idx)]
                  : 0U);
            vlSelfRef.alu_tb__DOT__alu_op_i = __Vtask_alu_tb__DOT__check_alu__0__op;
            __Vtask_alu_tb__DOT__check_alu__0__a = 
                ((9U >= (0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__i))
                  ? vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__corners
                 [(0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__i)]
                  : 0U);
            vlSelfRef.alu_tb__DOT__src1_i = __Vtask_alu_tb__DOT__check_alu__0__a;
            vlSelfRef.alu_tb__DOT__src2_i = __Vtask_alu_tb__DOT__check_alu__0__b;
            co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                                 nullptr, 
                                                 "tests/alu_tb.sv", 
                                                 59);
            __Vtask_alu_tb__DOT__check_alu__0__exp_res = 0U;
            __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl = 0U;
            __Vtask_alu_tb__DOT__check_alu__0__exp_carry = 0U;
            __Vtask_alu_tb__DOT__check_alu__0__shamt 
                = (0x1fU & __Vtask_alu_tb__DOT__check_alu__0__b);
            if ((8U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                        ? __Vtask_alu_tb__DOT__check_alu__0__b
                        : ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                            ? __Vtask_alu_tb__DOT__check_alu__0__b
                            : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                                ? (__Vtask_alu_tb__DOT__check_alu__0__a 
                                   & __Vtask_alu_tb__DOT__check_alu__0__b)
                                : (__Vtask_alu_tb__DOT__check_alu__0__a 
                                   | __Vtask_alu_tb__DOT__check_alu__0__b))));
            } else if ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                        ? ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                            ? VL_SHIFTRS_III(32,32,5, __Vtask_alu_tb__DOT__check_alu__0__a, (IData)(__Vtask_alu_tb__DOT__check_alu__0__shamt))
                            : (__Vtask_alu_tb__DOT__check_alu__0__a 
                               >> (IData)(__Vtask_alu_tb__DOT__check_alu__0__shamt)))
                        : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                            ? (__Vtask_alu_tb__DOT__check_alu__0__a 
                               ^ __Vtask_alu_tb__DOT__check_alu__0__b)
                            : ((__Vtask_alu_tb__DOT__check_alu__0__a 
                                < __Vtask_alu_tb__DOT__check_alu__0__b)
                                ? 1U : 0U)));
            } else if ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                        ? (VL_LTS_III(32, __Vtask_alu_tb__DOT__check_alu__0__a, __Vtask_alu_tb__DOT__check_alu__0__b)
                            ? 1U : 0U) : (__Vtask_alu_tb__DOT__check_alu__0__a 
                                          << (IData)(__Vtask_alu_tb__DOT__check_alu__0__shamt)));
            } else if ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                    = (0x1ffffffffULL & (1ULL + ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__0__a)) 
                                                 + (QData)((IData)(
                                                                   (~ __Vtask_alu_tb__DOT__check_alu__0__b))))));
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = (IData)(__Vtask_alu_tb__DOT__check_alu__0__temp_arith);
                __Vtask_alu_tb__DOT__check_alu__0__exp_carry 
                    = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                                     >> 0x20U)));
                __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl 
                    = (((__Vtask_alu_tb__DOT__check_alu__0__a 
                         >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__0__b 
                                       >> 0x1fU)) & 
                       ((__Vtask_alu_tb__DOT__check_alu__0__exp_res 
                         >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__0__a 
                                       >> 0x1fU)));
            } else {
                __Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                    = (0x1ffffffffULL & ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__0__a)) 
                                         + (QData)((IData)(__Vtask_alu_tb__DOT__check_alu__0__b))));
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = (IData)(__Vtask_alu_tb__DOT__check_alu__0__temp_arith);
                __Vtask_alu_tb__DOT__check_alu__0__exp_carry 
                    = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                                     >> 0x20U)));
                __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl 
                    = (((__Vtask_alu_tb__DOT__check_alu__0__a 
                         >> 0x1fU) == (__Vtask_alu_tb__DOT__check_alu__0__b 
                                       >> 0x1fU)) & 
                       ((__Vtask_alu_tb__DOT__check_alu__0__exp_res 
                         >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__0__a 
                                       >> 0x1fU)));
            }
            __Vtask_alu_tb__DOT__check_alu__0__exp_z 
                = (0U == __Vtask_alu_tb__DOT__check_alu__0__exp_res);
            __Vtask_alu_tb__DOT__check_alu__0__exp_s 
                = (__Vtask_alu_tb__DOT__check_alu__0__exp_res 
                   >> 0x1fU);
            vlSelfRef.alu_tb__DOT__total_tests = ((IData)(1U) 
                                                  + vlSelfRef.alu_tb__DOT__total_tests);
            if (VL_UNLIKELY((((((vlSelfRef.alu_tb__DOT__res_o 
                                 != __Vtask_alu_tb__DOT__check_alu__0__exp_res) 
                                | ((IData)(vlSelfRef.alu_tb__DOT__z_o) 
                                   != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_z))) 
                               | ((vlSelfRef.alu_tb__DOT__res_o 
                                   >> 0x1fU) != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_s))) 
                              | ((IData)(vlSelfRef.alu_tb__DOT__ovfl_o) 
                                 != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_ovfl))) 
                             | ((IData)(vlSelfRef.alu_tb__DOT__carry_o) 
                                != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_carry))))) {
                VL_WRITEF_NX("[FAIL] Test #%0d (%@) | OP=%0# | A=0x%08x B=0x%08x\n       EXP: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n       GOT: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n",0,
                             32,vlSelfRef.alu_tb__DOT__total_tests,
                             -1,&(__Vtask_alu_tb__DOT__check_alu__0__test_name),
                             4,(IData)(__Vtask_alu_tb__DOT__check_alu__0__op),
                             32,__Vtask_alu_tb__DOT__check_alu__0__a,
                             32,__Vtask_alu_tb__DOT__check_alu__0__b,
                             32,__Vtask_alu_tb__DOT__check_alu__0__exp_res,
                             1,(IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_z),
                             1,__Vtask_alu_tb__DOT__check_alu__0__exp_s,
                             1,(IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_ovfl),
                             1,__Vtask_alu_tb__DOT__check_alu__0__exp_carry,
                             32,vlSelfRef.alu_tb__DOT__res_o,
                             1,(IData)(vlSelfRef.alu_tb__DOT__z_o),
                             1,(vlSelfRef.alu_tb__DOT__res_o 
                                >> 0x1fU),1,(IData)(vlSelfRef.alu_tb__DOT__ovfl_o),
                             1,vlSelfRef.alu_tb__DOT__carry_o);
                vlSelfRef.alu_tb__DOT__error_count 
                    = ((IData)(1U) + vlSelfRef.alu_tb__DOT__error_count);
            }
            __Vtask_alu_tb__DOT__check_alu__0__test_name = 
                std::string{"Corner Matrix"};
            __Vtask_alu_tb__DOT__check_alu__0__b = 
                vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__corners
                [7U];
            __Vtask_alu_tb__DOT__check_alu__0__op = 
                ((9U >= (0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__op_idx))
                  ? vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__all_ops
                 [(0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__op_idx)]
                  : 0U);
            vlSelfRef.alu_tb__DOT__alu_op_i = __Vtask_alu_tb__DOT__check_alu__0__op;
            __Vtask_alu_tb__DOT__check_alu__0__a = 
                ((9U >= (0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__i))
                  ? vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__corners
                 [(0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__i)]
                  : 0U);
            vlSelfRef.alu_tb__DOT__src1_i = __Vtask_alu_tb__DOT__check_alu__0__a;
            vlSelfRef.alu_tb__DOT__src2_i = __Vtask_alu_tb__DOT__check_alu__0__b;
            co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                                 nullptr, 
                                                 "tests/alu_tb.sv", 
                                                 59);
            __Vtask_alu_tb__DOT__check_alu__0__exp_res = 0U;
            __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl = 0U;
            __Vtask_alu_tb__DOT__check_alu__0__exp_carry = 0U;
            __Vtask_alu_tb__DOT__check_alu__0__shamt 
                = (0x1fU & __Vtask_alu_tb__DOT__check_alu__0__b);
            if ((8U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                        ? __Vtask_alu_tb__DOT__check_alu__0__b
                        : ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                            ? __Vtask_alu_tb__DOT__check_alu__0__b
                            : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                                ? (__Vtask_alu_tb__DOT__check_alu__0__a 
                                   & __Vtask_alu_tb__DOT__check_alu__0__b)
                                : (__Vtask_alu_tb__DOT__check_alu__0__a 
                                   | __Vtask_alu_tb__DOT__check_alu__0__b))));
            } else if ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                        ? ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                            ? VL_SHIFTRS_III(32,32,5, __Vtask_alu_tb__DOT__check_alu__0__a, (IData)(__Vtask_alu_tb__DOT__check_alu__0__shamt))
                            : (__Vtask_alu_tb__DOT__check_alu__0__a 
                               >> (IData)(__Vtask_alu_tb__DOT__check_alu__0__shamt)))
                        : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                            ? (__Vtask_alu_tb__DOT__check_alu__0__a 
                               ^ __Vtask_alu_tb__DOT__check_alu__0__b)
                            : ((__Vtask_alu_tb__DOT__check_alu__0__a 
                                < __Vtask_alu_tb__DOT__check_alu__0__b)
                                ? 1U : 0U)));
            } else if ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                        ? (VL_LTS_III(32, __Vtask_alu_tb__DOT__check_alu__0__a, __Vtask_alu_tb__DOT__check_alu__0__b)
                            ? 1U : 0U) : (__Vtask_alu_tb__DOT__check_alu__0__a 
                                          << (IData)(__Vtask_alu_tb__DOT__check_alu__0__shamt)));
            } else if ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                    = (0x1ffffffffULL & (1ULL + ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__0__a)) 
                                                 + (QData)((IData)(
                                                                   (~ __Vtask_alu_tb__DOT__check_alu__0__b))))));
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = (IData)(__Vtask_alu_tb__DOT__check_alu__0__temp_arith);
                __Vtask_alu_tb__DOT__check_alu__0__exp_carry 
                    = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                                     >> 0x20U)));
                __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl 
                    = (((__Vtask_alu_tb__DOT__check_alu__0__a 
                         >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__0__b 
                                       >> 0x1fU)) & 
                       ((__Vtask_alu_tb__DOT__check_alu__0__exp_res 
                         >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__0__a 
                                       >> 0x1fU)));
            } else {
                __Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                    = (0x1ffffffffULL & ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__0__a)) 
                                         + (QData)((IData)(__Vtask_alu_tb__DOT__check_alu__0__b))));
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = (IData)(__Vtask_alu_tb__DOT__check_alu__0__temp_arith);
                __Vtask_alu_tb__DOT__check_alu__0__exp_carry 
                    = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                                     >> 0x20U)));
                __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl 
                    = (((__Vtask_alu_tb__DOT__check_alu__0__a 
                         >> 0x1fU) == (__Vtask_alu_tb__DOT__check_alu__0__b 
                                       >> 0x1fU)) & 
                       ((__Vtask_alu_tb__DOT__check_alu__0__exp_res 
                         >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__0__a 
                                       >> 0x1fU)));
            }
            __Vtask_alu_tb__DOT__check_alu__0__exp_z 
                = (0U == __Vtask_alu_tb__DOT__check_alu__0__exp_res);
            __Vtask_alu_tb__DOT__check_alu__0__exp_s 
                = (__Vtask_alu_tb__DOT__check_alu__0__exp_res 
                   >> 0x1fU);
            vlSelfRef.alu_tb__DOT__total_tests = ((IData)(1U) 
                                                  + vlSelfRef.alu_tb__DOT__total_tests);
            if (VL_UNLIKELY((((((vlSelfRef.alu_tb__DOT__res_o 
                                 != __Vtask_alu_tb__DOT__check_alu__0__exp_res) 
                                | ((IData)(vlSelfRef.alu_tb__DOT__z_o) 
                                   != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_z))) 
                               | ((vlSelfRef.alu_tb__DOT__res_o 
                                   >> 0x1fU) != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_s))) 
                              | ((IData)(vlSelfRef.alu_tb__DOT__ovfl_o) 
                                 != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_ovfl))) 
                             | ((IData)(vlSelfRef.alu_tb__DOT__carry_o) 
                                != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_carry))))) {
                VL_WRITEF_NX("[FAIL] Test #%0d (%@) | OP=%0# | A=0x%08x B=0x%08x\n       EXP: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n       GOT: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n",0,
                             32,vlSelfRef.alu_tb__DOT__total_tests,
                             -1,&(__Vtask_alu_tb__DOT__check_alu__0__test_name),
                             4,(IData)(__Vtask_alu_tb__DOT__check_alu__0__op),
                             32,__Vtask_alu_tb__DOT__check_alu__0__a,
                             32,__Vtask_alu_tb__DOT__check_alu__0__b,
                             32,__Vtask_alu_tb__DOT__check_alu__0__exp_res,
                             1,(IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_z),
                             1,__Vtask_alu_tb__DOT__check_alu__0__exp_s,
                             1,(IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_ovfl),
                             1,__Vtask_alu_tb__DOT__check_alu__0__exp_carry,
                             32,vlSelfRef.alu_tb__DOT__res_o,
                             1,(IData)(vlSelfRef.alu_tb__DOT__z_o),
                             1,(vlSelfRef.alu_tb__DOT__res_o 
                                >> 0x1fU),1,(IData)(vlSelfRef.alu_tb__DOT__ovfl_o),
                             1,vlSelfRef.alu_tb__DOT__carry_o);
                vlSelfRef.alu_tb__DOT__error_count 
                    = ((IData)(1U) + vlSelfRef.alu_tb__DOT__error_count);
            }
            __Vtask_alu_tb__DOT__check_alu__0__test_name = 
                std::string{"Corner Matrix"};
            __Vtask_alu_tb__DOT__check_alu__0__b = 
                vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__corners
                [8U];
            __Vtask_alu_tb__DOT__check_alu__0__op = 
                ((9U >= (0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__op_idx))
                  ? vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__all_ops
                 [(0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__op_idx)]
                  : 0U);
            vlSelfRef.alu_tb__DOT__alu_op_i = __Vtask_alu_tb__DOT__check_alu__0__op;
            __Vtask_alu_tb__DOT__check_alu__0__a = 
                ((9U >= (0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__i))
                  ? vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__corners
                 [(0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__i)]
                  : 0U);
            vlSelfRef.alu_tb__DOT__src1_i = __Vtask_alu_tb__DOT__check_alu__0__a;
            vlSelfRef.alu_tb__DOT__src2_i = __Vtask_alu_tb__DOT__check_alu__0__b;
            co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                                 nullptr, 
                                                 "tests/alu_tb.sv", 
                                                 59);
            __Vtask_alu_tb__DOT__check_alu__0__exp_res = 0U;
            __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl = 0U;
            __Vtask_alu_tb__DOT__check_alu__0__exp_carry = 0U;
            __Vtask_alu_tb__DOT__check_alu__0__shamt 
                = (0x1fU & __Vtask_alu_tb__DOT__check_alu__0__b);
            if ((8U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                        ? __Vtask_alu_tb__DOT__check_alu__0__b
                        : ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                            ? __Vtask_alu_tb__DOT__check_alu__0__b
                            : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                                ? (__Vtask_alu_tb__DOT__check_alu__0__a 
                                   & __Vtask_alu_tb__DOT__check_alu__0__b)
                                : (__Vtask_alu_tb__DOT__check_alu__0__a 
                                   | __Vtask_alu_tb__DOT__check_alu__0__b))));
            } else if ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                        ? ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                            ? VL_SHIFTRS_III(32,32,5, __Vtask_alu_tb__DOT__check_alu__0__a, (IData)(__Vtask_alu_tb__DOT__check_alu__0__shamt))
                            : (__Vtask_alu_tb__DOT__check_alu__0__a 
                               >> (IData)(__Vtask_alu_tb__DOT__check_alu__0__shamt)))
                        : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                            ? (__Vtask_alu_tb__DOT__check_alu__0__a 
                               ^ __Vtask_alu_tb__DOT__check_alu__0__b)
                            : ((__Vtask_alu_tb__DOT__check_alu__0__a 
                                < __Vtask_alu_tb__DOT__check_alu__0__b)
                                ? 1U : 0U)));
            } else if ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                        ? (VL_LTS_III(32, __Vtask_alu_tb__DOT__check_alu__0__a, __Vtask_alu_tb__DOT__check_alu__0__b)
                            ? 1U : 0U) : (__Vtask_alu_tb__DOT__check_alu__0__a 
                                          << (IData)(__Vtask_alu_tb__DOT__check_alu__0__shamt)));
            } else if ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                    = (0x1ffffffffULL & (1ULL + ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__0__a)) 
                                                 + (QData)((IData)(
                                                                   (~ __Vtask_alu_tb__DOT__check_alu__0__b))))));
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = (IData)(__Vtask_alu_tb__DOT__check_alu__0__temp_arith);
                __Vtask_alu_tb__DOT__check_alu__0__exp_carry 
                    = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                                     >> 0x20U)));
                __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl 
                    = (((__Vtask_alu_tb__DOT__check_alu__0__a 
                         >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__0__b 
                                       >> 0x1fU)) & 
                       ((__Vtask_alu_tb__DOT__check_alu__0__exp_res 
                         >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__0__a 
                                       >> 0x1fU)));
            } else {
                __Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                    = (0x1ffffffffULL & ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__0__a)) 
                                         + (QData)((IData)(__Vtask_alu_tb__DOT__check_alu__0__b))));
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = (IData)(__Vtask_alu_tb__DOT__check_alu__0__temp_arith);
                __Vtask_alu_tb__DOT__check_alu__0__exp_carry 
                    = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                                     >> 0x20U)));
                __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl 
                    = (((__Vtask_alu_tb__DOT__check_alu__0__a 
                         >> 0x1fU) == (__Vtask_alu_tb__DOT__check_alu__0__b 
                                       >> 0x1fU)) & 
                       ((__Vtask_alu_tb__DOT__check_alu__0__exp_res 
                         >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__0__a 
                                       >> 0x1fU)));
            }
            __Vtask_alu_tb__DOT__check_alu__0__exp_z 
                = (0U == __Vtask_alu_tb__DOT__check_alu__0__exp_res);
            __Vtask_alu_tb__DOT__check_alu__0__exp_s 
                = (__Vtask_alu_tb__DOT__check_alu__0__exp_res 
                   >> 0x1fU);
            vlSelfRef.alu_tb__DOT__total_tests = ((IData)(1U) 
                                                  + vlSelfRef.alu_tb__DOT__total_tests);
            if (VL_UNLIKELY((((((vlSelfRef.alu_tb__DOT__res_o 
                                 != __Vtask_alu_tb__DOT__check_alu__0__exp_res) 
                                | ((IData)(vlSelfRef.alu_tb__DOT__z_o) 
                                   != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_z))) 
                               | ((vlSelfRef.alu_tb__DOT__res_o 
                                   >> 0x1fU) != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_s))) 
                              | ((IData)(vlSelfRef.alu_tb__DOT__ovfl_o) 
                                 != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_ovfl))) 
                             | ((IData)(vlSelfRef.alu_tb__DOT__carry_o) 
                                != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_carry))))) {
                VL_WRITEF_NX("[FAIL] Test #%0d (%@) | OP=%0# | A=0x%08x B=0x%08x\n       EXP: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n       GOT: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n",0,
                             32,vlSelfRef.alu_tb__DOT__total_tests,
                             -1,&(__Vtask_alu_tb__DOT__check_alu__0__test_name),
                             4,(IData)(__Vtask_alu_tb__DOT__check_alu__0__op),
                             32,__Vtask_alu_tb__DOT__check_alu__0__a,
                             32,__Vtask_alu_tb__DOT__check_alu__0__b,
                             32,__Vtask_alu_tb__DOT__check_alu__0__exp_res,
                             1,(IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_z),
                             1,__Vtask_alu_tb__DOT__check_alu__0__exp_s,
                             1,(IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_ovfl),
                             1,__Vtask_alu_tb__DOT__check_alu__0__exp_carry,
                             32,vlSelfRef.alu_tb__DOT__res_o,
                             1,(IData)(vlSelfRef.alu_tb__DOT__z_o),
                             1,(vlSelfRef.alu_tb__DOT__res_o 
                                >> 0x1fU),1,(IData)(vlSelfRef.alu_tb__DOT__ovfl_o),
                             1,vlSelfRef.alu_tb__DOT__carry_o);
                vlSelfRef.alu_tb__DOT__error_count 
                    = ((IData)(1U) + vlSelfRef.alu_tb__DOT__error_count);
            }
            __Vtask_alu_tb__DOT__check_alu__0__op = 
                ((9U >= (0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__op_idx))
                  ? vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__all_ops
                 [(0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__op_idx)]
                  : 0U);
            __Vtask_alu_tb__DOT__check_alu__0__a = 
                ((9U >= (0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__i))
                  ? vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__corners
                 [(0xfU & alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__i)]
                  : 0U);
            __Vtask_alu_tb__DOT__check_alu__0__test_name = 
                std::string{"Corner Matrix"};
            __Vtask_alu_tb__DOT__check_alu__0__b = 
                vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__corners
                [9U];
            vlSelfRef.alu_tb__DOT__alu_op_i = __Vtask_alu_tb__DOT__check_alu__0__op;
            vlSelfRef.alu_tb__DOT__src1_i = __Vtask_alu_tb__DOT__check_alu__0__a;
            vlSelfRef.alu_tb__DOT__src2_i = __Vtask_alu_tb__DOT__check_alu__0__b;
            co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                                 nullptr, 
                                                 "tests/alu_tb.sv", 
                                                 59);
            __Vtask_alu_tb__DOT__check_alu__0__exp_res = 0U;
            __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl = 0U;
            __Vtask_alu_tb__DOT__check_alu__0__exp_carry = 0U;
            __Vtask_alu_tb__DOT__check_alu__0__shamt 
                = (0x1fU & __Vtask_alu_tb__DOT__check_alu__0__b);
            if ((8U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                        ? __Vtask_alu_tb__DOT__check_alu__0__b
                        : ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                            ? __Vtask_alu_tb__DOT__check_alu__0__b
                            : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                                ? (__Vtask_alu_tb__DOT__check_alu__0__a 
                                   & __Vtask_alu_tb__DOT__check_alu__0__b)
                                : (__Vtask_alu_tb__DOT__check_alu__0__a 
                                   | __Vtask_alu_tb__DOT__check_alu__0__b))));
            } else if ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                        ? ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                            ? VL_SHIFTRS_III(32,32,5, __Vtask_alu_tb__DOT__check_alu__0__a, (IData)(__Vtask_alu_tb__DOT__check_alu__0__shamt))
                            : (__Vtask_alu_tb__DOT__check_alu__0__a 
                               >> (IData)(__Vtask_alu_tb__DOT__check_alu__0__shamt)))
                        : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                            ? (__Vtask_alu_tb__DOT__check_alu__0__a 
                               ^ __Vtask_alu_tb__DOT__check_alu__0__b)
                            : ((__Vtask_alu_tb__DOT__check_alu__0__a 
                                < __Vtask_alu_tb__DOT__check_alu__0__b)
                                ? 1U : 0U)));
            } else if ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))
                        ? (VL_LTS_III(32, __Vtask_alu_tb__DOT__check_alu__0__a, __Vtask_alu_tb__DOT__check_alu__0__b)
                            ? 1U : 0U) : (__Vtask_alu_tb__DOT__check_alu__0__a 
                                          << (IData)(__Vtask_alu_tb__DOT__check_alu__0__shamt)));
            } else if ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__0__op))) {
                __Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                    = (0x1ffffffffULL & (1ULL + ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__0__a)) 
                                                 + (QData)((IData)(
                                                                   (~ __Vtask_alu_tb__DOT__check_alu__0__b))))));
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = (IData)(__Vtask_alu_tb__DOT__check_alu__0__temp_arith);
                __Vtask_alu_tb__DOT__check_alu__0__exp_carry 
                    = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                                     >> 0x20U)));
                __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl 
                    = (((__Vtask_alu_tb__DOT__check_alu__0__a 
                         >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__0__b 
                                       >> 0x1fU)) & 
                       ((__Vtask_alu_tb__DOT__check_alu__0__exp_res 
                         >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__0__a 
                                       >> 0x1fU)));
            } else {
                __Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                    = (0x1ffffffffULL & ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__0__a)) 
                                         + (QData)((IData)(__Vtask_alu_tb__DOT__check_alu__0__b))));
                __Vtask_alu_tb__DOT__check_alu__0__exp_res 
                    = (IData)(__Vtask_alu_tb__DOT__check_alu__0__temp_arith);
                __Vtask_alu_tb__DOT__check_alu__0__exp_carry 
                    = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__0__temp_arith 
                                     >> 0x20U)));
                __Vtask_alu_tb__DOT__check_alu__0__exp_ovfl 
                    = (((__Vtask_alu_tb__DOT__check_alu__0__a 
                         >> 0x1fU) == (__Vtask_alu_tb__DOT__check_alu__0__b 
                                       >> 0x1fU)) & 
                       ((__Vtask_alu_tb__DOT__check_alu__0__exp_res 
                         >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__0__a 
                                       >> 0x1fU)));
            }
            __Vtask_alu_tb__DOT__check_alu__0__exp_z 
                = (0U == __Vtask_alu_tb__DOT__check_alu__0__exp_res);
            __Vtask_alu_tb__DOT__check_alu__0__exp_s 
                = (__Vtask_alu_tb__DOT__check_alu__0__exp_res 
                   >> 0x1fU);
            vlSelfRef.alu_tb__DOT__total_tests = ((IData)(1U) 
                                                  + vlSelfRef.alu_tb__DOT__total_tests);
            if (VL_UNLIKELY((((((vlSelfRef.alu_tb__DOT__res_o 
                                 != __Vtask_alu_tb__DOT__check_alu__0__exp_res) 
                                | ((IData)(vlSelfRef.alu_tb__DOT__z_o) 
                                   != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_z))) 
                               | ((vlSelfRef.alu_tb__DOT__res_o 
                                   >> 0x1fU) != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_s))) 
                              | ((IData)(vlSelfRef.alu_tb__DOT__ovfl_o) 
                                 != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_ovfl))) 
                             | ((IData)(vlSelfRef.alu_tb__DOT__carry_o) 
                                != (IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_carry))))) {
                VL_WRITEF_NX("[FAIL] Test #%0d (%@) | OP=%0# | A=0x%08x B=0x%08x\n       EXP: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n       GOT: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n",0,
                             32,vlSelfRef.alu_tb__DOT__total_tests,
                             -1,&(__Vtask_alu_tb__DOT__check_alu__0__test_name),
                             4,(IData)(__Vtask_alu_tb__DOT__check_alu__0__op),
                             32,__Vtask_alu_tb__DOT__check_alu__0__a,
                             32,__Vtask_alu_tb__DOT__check_alu__0__b,
                             32,__Vtask_alu_tb__DOT__check_alu__0__exp_res,
                             1,(IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_z),
                             1,__Vtask_alu_tb__DOT__check_alu__0__exp_s,
                             1,(IData)(__Vtask_alu_tb__DOT__check_alu__0__exp_ovfl),
                             1,__Vtask_alu_tb__DOT__check_alu__0__exp_carry,
                             32,vlSelfRef.alu_tb__DOT__res_o,
                             1,(IData)(vlSelfRef.alu_tb__DOT__z_o),
                             1,(vlSelfRef.alu_tb__DOT__res_o 
                                >> 0x1fU),1,(IData)(vlSelfRef.alu_tb__DOT__ovfl_o),
                             1,vlSelfRef.alu_tb__DOT__carry_o);
                vlSelfRef.alu_tb__DOT__error_count 
                    = ((IData)(1U) + vlSelfRef.alu_tb__DOT__error_count);
            }
            alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__i 
                = ((IData)(1U) + alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__i);
        }
        alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__op_idx 
            = ((IData)(1U) + alu_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__op_idx);
    }
    alu_tb__DOT__unnamedblk1__DOT__unnamedblk5__DOT__sh = 0U;
    while (VL_GTS_III(32, 0x20U, alu_tb__DOT__unnamedblk1__DOT__unnamedblk5__DOT__sh)) {
        __Vtask_alu_tb__DOT__check_alu__1__test_name = 
            std::string{"SLL Sweep"};
        __Vtask_alu_tb__DOT__check_alu__1__b = alu_tb__DOT__unnamedblk1__DOT__unnamedblk5__DOT__sh;
        __Vtask_alu_tb__DOT__check_alu__1__a = 0x80000001U;
        __Vtask_alu_tb__DOT__check_alu__1__op = 2U;
        vlSelfRef.alu_tb__DOT__alu_op_i = __Vtask_alu_tb__DOT__check_alu__1__op;
        vlSelfRef.alu_tb__DOT__src1_i = __Vtask_alu_tb__DOT__check_alu__1__a;
        vlSelfRef.alu_tb__DOT__src2_i = __Vtask_alu_tb__DOT__check_alu__1__b;
        co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                             nullptr, 
                                             "tests/alu_tb.sv", 
                                             59);
        __Vtask_alu_tb__DOT__check_alu__1__exp_res = 0U;
        __Vtask_alu_tb__DOT__check_alu__1__exp_ovfl = 0U;
        __Vtask_alu_tb__DOT__check_alu__1__exp_carry = 0U;
        __Vtask_alu_tb__DOT__check_alu__1__shamt = 
            (0x1fU & __Vtask_alu_tb__DOT__check_alu__1__b);
        if ((8U & (IData)(__Vtask_alu_tb__DOT__check_alu__1__op))) {
            __Vtask_alu_tb__DOT__check_alu__1__exp_res 
                = ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__1__op))
                    ? __Vtask_alu_tb__DOT__check_alu__1__b
                    : ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__1__op))
                        ? __Vtask_alu_tb__DOT__check_alu__1__b
                        : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__1__op))
                            ? (__Vtask_alu_tb__DOT__check_alu__1__a 
                               & __Vtask_alu_tb__DOT__check_alu__1__b)
                            : (__Vtask_alu_tb__DOT__check_alu__1__a 
                               | __Vtask_alu_tb__DOT__check_alu__1__b))));
        } else if ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__1__op))) {
            __Vtask_alu_tb__DOT__check_alu__1__exp_res 
                = ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__1__op))
                    ? ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__1__op))
                        ? VL_SHIFTRS_III(32,32,5, __Vtask_alu_tb__DOT__check_alu__1__a, (IData)(__Vtask_alu_tb__DOT__check_alu__1__shamt))
                        : (__Vtask_alu_tb__DOT__check_alu__1__a 
                           >> (IData)(__Vtask_alu_tb__DOT__check_alu__1__shamt)))
                    : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__1__op))
                        ? (__Vtask_alu_tb__DOT__check_alu__1__a 
                           ^ __Vtask_alu_tb__DOT__check_alu__1__b)
                        : ((__Vtask_alu_tb__DOT__check_alu__1__a 
                            < __Vtask_alu_tb__DOT__check_alu__1__b)
                            ? 1U : 0U)));
        } else if ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__1__op))) {
            __Vtask_alu_tb__DOT__check_alu__1__exp_res 
                = ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__1__op))
                    ? (VL_LTS_III(32, __Vtask_alu_tb__DOT__check_alu__1__a, __Vtask_alu_tb__DOT__check_alu__1__b)
                        ? 1U : 0U) : (__Vtask_alu_tb__DOT__check_alu__1__a 
                                      << (IData)(__Vtask_alu_tb__DOT__check_alu__1__shamt)));
        } else if ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__1__op))) {
            __Vtask_alu_tb__DOT__check_alu__1__temp_arith 
                = (0x1ffffffffULL & (1ULL + ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__1__a)) 
                                             + (QData)((IData)(
                                                               (~ __Vtask_alu_tb__DOT__check_alu__1__b))))));
            __Vtask_alu_tb__DOT__check_alu__1__exp_res 
                = (IData)(__Vtask_alu_tb__DOT__check_alu__1__temp_arith);
            __Vtask_alu_tb__DOT__check_alu__1__exp_carry 
                = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__1__temp_arith 
                                 >> 0x20U)));
            __Vtask_alu_tb__DOT__check_alu__1__exp_ovfl 
                = (((__Vtask_alu_tb__DOT__check_alu__1__a 
                     >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__1__b 
                                   >> 0x1fU)) & ((__Vtask_alu_tb__DOT__check_alu__1__exp_res 
                                                  >> 0x1fU) 
                                                 != 
                                                 (__Vtask_alu_tb__DOT__check_alu__1__a 
                                                  >> 0x1fU)));
        } else {
            __Vtask_alu_tb__DOT__check_alu__1__temp_arith 
                = (0x1ffffffffULL & ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__1__a)) 
                                     + (QData)((IData)(__Vtask_alu_tb__DOT__check_alu__1__b))));
            __Vtask_alu_tb__DOT__check_alu__1__exp_res 
                = (IData)(__Vtask_alu_tb__DOT__check_alu__1__temp_arith);
            __Vtask_alu_tb__DOT__check_alu__1__exp_carry 
                = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__1__temp_arith 
                                 >> 0x20U)));
            __Vtask_alu_tb__DOT__check_alu__1__exp_ovfl 
                = (((__Vtask_alu_tb__DOT__check_alu__1__a 
                     >> 0x1fU) == (__Vtask_alu_tb__DOT__check_alu__1__b 
                                   >> 0x1fU)) & ((__Vtask_alu_tb__DOT__check_alu__1__exp_res 
                                                  >> 0x1fU) 
                                                 != 
                                                 (__Vtask_alu_tb__DOT__check_alu__1__a 
                                                  >> 0x1fU)));
        }
        __Vtask_alu_tb__DOT__check_alu__1__exp_z = 
            (0U == __Vtask_alu_tb__DOT__check_alu__1__exp_res);
        __Vtask_alu_tb__DOT__check_alu__1__exp_s = 
            (__Vtask_alu_tb__DOT__check_alu__1__exp_res 
             >> 0x1fU);
        vlSelfRef.alu_tb__DOT__total_tests = ((IData)(1U) 
                                              + vlSelfRef.alu_tb__DOT__total_tests);
        if (VL_UNLIKELY((((((vlSelfRef.alu_tb__DOT__res_o 
                             != __Vtask_alu_tb__DOT__check_alu__1__exp_res) 
                            | ((IData)(vlSelfRef.alu_tb__DOT__z_o) 
                               != (IData)(__Vtask_alu_tb__DOT__check_alu__1__exp_z))) 
                           | ((vlSelfRef.alu_tb__DOT__res_o 
                               >> 0x1fU) != (IData)(__Vtask_alu_tb__DOT__check_alu__1__exp_s))) 
                          | ((IData)(vlSelfRef.alu_tb__DOT__ovfl_o) 
                             != (IData)(__Vtask_alu_tb__DOT__check_alu__1__exp_ovfl))) 
                         | ((IData)(vlSelfRef.alu_tb__DOT__carry_o) 
                            != (IData)(__Vtask_alu_tb__DOT__check_alu__1__exp_carry))))) {
            VL_WRITEF_NX("[FAIL] Test #%0d (%@) | OP=%0# | A=0x%08x B=0x%08x\n       EXP: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n       GOT: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n",0,
                         32,vlSelfRef.alu_tb__DOT__total_tests,
                         -1,&(__Vtask_alu_tb__DOT__check_alu__1__test_name),
                         4,(IData)(__Vtask_alu_tb__DOT__check_alu__1__op),
                         32,__Vtask_alu_tb__DOT__check_alu__1__a,
                         32,__Vtask_alu_tb__DOT__check_alu__1__b,
                         32,__Vtask_alu_tb__DOT__check_alu__1__exp_res,
                         1,(IData)(__Vtask_alu_tb__DOT__check_alu__1__exp_z),
                         1,__Vtask_alu_tb__DOT__check_alu__1__exp_s,
                         1,(IData)(__Vtask_alu_tb__DOT__check_alu__1__exp_ovfl),
                         1,__Vtask_alu_tb__DOT__check_alu__1__exp_carry,
                         32,vlSelfRef.alu_tb__DOT__res_o,
                         1,(IData)(vlSelfRef.alu_tb__DOT__z_o),
                         1,(vlSelfRef.alu_tb__DOT__res_o 
                            >> 0x1fU),1,(IData)(vlSelfRef.alu_tb__DOT__ovfl_o),
                         1,vlSelfRef.alu_tb__DOT__carry_o);
            vlSelfRef.alu_tb__DOT__error_count = ((IData)(1U) 
                                                  + vlSelfRef.alu_tb__DOT__error_count);
        }
        __Vtask_alu_tb__DOT__check_alu__2__test_name = 
            std::string{"SRL Sweep"};
        __Vtask_alu_tb__DOT__check_alu__2__b = alu_tb__DOT__unnamedblk1__DOT__unnamedblk5__DOT__sh;
        __Vtask_alu_tb__DOT__check_alu__2__a = 0x80000001U;
        __Vtask_alu_tb__DOT__check_alu__2__op = 6U;
        vlSelfRef.alu_tb__DOT__alu_op_i = __Vtask_alu_tb__DOT__check_alu__2__op;
        vlSelfRef.alu_tb__DOT__src1_i = __Vtask_alu_tb__DOT__check_alu__2__a;
        vlSelfRef.alu_tb__DOT__src2_i = __Vtask_alu_tb__DOT__check_alu__2__b;
        co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                             nullptr, 
                                             "tests/alu_tb.sv", 
                                             59);
        __Vtask_alu_tb__DOT__check_alu__2__exp_res = 0U;
        __Vtask_alu_tb__DOT__check_alu__2__exp_ovfl = 0U;
        __Vtask_alu_tb__DOT__check_alu__2__exp_carry = 0U;
        __Vtask_alu_tb__DOT__check_alu__2__shamt = 
            (0x1fU & __Vtask_alu_tb__DOT__check_alu__2__b);
        if ((8U & (IData)(__Vtask_alu_tb__DOT__check_alu__2__op))) {
            __Vtask_alu_tb__DOT__check_alu__2__exp_res 
                = ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__2__op))
                    ? __Vtask_alu_tb__DOT__check_alu__2__b
                    : ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__2__op))
                        ? __Vtask_alu_tb__DOT__check_alu__2__b
                        : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__2__op))
                            ? (__Vtask_alu_tb__DOT__check_alu__2__a 
                               & __Vtask_alu_tb__DOT__check_alu__2__b)
                            : (__Vtask_alu_tb__DOT__check_alu__2__a 
                               | __Vtask_alu_tb__DOT__check_alu__2__b))));
        } else if ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__2__op))) {
            __Vtask_alu_tb__DOT__check_alu__2__exp_res 
                = ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__2__op))
                    ? ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__2__op))
                        ? VL_SHIFTRS_III(32,32,5, __Vtask_alu_tb__DOT__check_alu__2__a, (IData)(__Vtask_alu_tb__DOT__check_alu__2__shamt))
                        : (__Vtask_alu_tb__DOT__check_alu__2__a 
                           >> (IData)(__Vtask_alu_tb__DOT__check_alu__2__shamt)))
                    : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__2__op))
                        ? (__Vtask_alu_tb__DOT__check_alu__2__a 
                           ^ __Vtask_alu_tb__DOT__check_alu__2__b)
                        : ((__Vtask_alu_tb__DOT__check_alu__2__a 
                            < __Vtask_alu_tb__DOT__check_alu__2__b)
                            ? 1U : 0U)));
        } else if ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__2__op))) {
            __Vtask_alu_tb__DOT__check_alu__2__exp_res 
                = ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__2__op))
                    ? (VL_LTS_III(32, __Vtask_alu_tb__DOT__check_alu__2__a, __Vtask_alu_tb__DOT__check_alu__2__b)
                        ? 1U : 0U) : (__Vtask_alu_tb__DOT__check_alu__2__a 
                                      << (IData)(__Vtask_alu_tb__DOT__check_alu__2__shamt)));
        } else if ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__2__op))) {
            __Vtask_alu_tb__DOT__check_alu__2__temp_arith 
                = (0x1ffffffffULL & (1ULL + ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__2__a)) 
                                             + (QData)((IData)(
                                                               (~ __Vtask_alu_tb__DOT__check_alu__2__b))))));
            __Vtask_alu_tb__DOT__check_alu__2__exp_res 
                = (IData)(__Vtask_alu_tb__DOT__check_alu__2__temp_arith);
            __Vtask_alu_tb__DOT__check_alu__2__exp_carry 
                = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__2__temp_arith 
                                 >> 0x20U)));
            __Vtask_alu_tb__DOT__check_alu__2__exp_ovfl 
                = (((__Vtask_alu_tb__DOT__check_alu__2__a 
                     >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__2__b 
                                   >> 0x1fU)) & ((__Vtask_alu_tb__DOT__check_alu__2__exp_res 
                                                  >> 0x1fU) 
                                                 != 
                                                 (__Vtask_alu_tb__DOT__check_alu__2__a 
                                                  >> 0x1fU)));
        } else {
            __Vtask_alu_tb__DOT__check_alu__2__temp_arith 
                = (0x1ffffffffULL & ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__2__a)) 
                                     + (QData)((IData)(__Vtask_alu_tb__DOT__check_alu__2__b))));
            __Vtask_alu_tb__DOT__check_alu__2__exp_res 
                = (IData)(__Vtask_alu_tb__DOT__check_alu__2__temp_arith);
            __Vtask_alu_tb__DOT__check_alu__2__exp_carry 
                = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__2__temp_arith 
                                 >> 0x20U)));
            __Vtask_alu_tb__DOT__check_alu__2__exp_ovfl 
                = (((__Vtask_alu_tb__DOT__check_alu__2__a 
                     >> 0x1fU) == (__Vtask_alu_tb__DOT__check_alu__2__b 
                                   >> 0x1fU)) & ((__Vtask_alu_tb__DOT__check_alu__2__exp_res 
                                                  >> 0x1fU) 
                                                 != 
                                                 (__Vtask_alu_tb__DOT__check_alu__2__a 
                                                  >> 0x1fU)));
        }
        __Vtask_alu_tb__DOT__check_alu__2__exp_z = 
            (0U == __Vtask_alu_tb__DOT__check_alu__2__exp_res);
        __Vtask_alu_tb__DOT__check_alu__2__exp_s = 
            (__Vtask_alu_tb__DOT__check_alu__2__exp_res 
             >> 0x1fU);
        vlSelfRef.alu_tb__DOT__total_tests = ((IData)(1U) 
                                              + vlSelfRef.alu_tb__DOT__total_tests);
        if (VL_UNLIKELY((((((vlSelfRef.alu_tb__DOT__res_o 
                             != __Vtask_alu_tb__DOT__check_alu__2__exp_res) 
                            | ((IData)(vlSelfRef.alu_tb__DOT__z_o) 
                               != (IData)(__Vtask_alu_tb__DOT__check_alu__2__exp_z))) 
                           | ((vlSelfRef.alu_tb__DOT__res_o 
                               >> 0x1fU) != (IData)(__Vtask_alu_tb__DOT__check_alu__2__exp_s))) 
                          | ((IData)(vlSelfRef.alu_tb__DOT__ovfl_o) 
                             != (IData)(__Vtask_alu_tb__DOT__check_alu__2__exp_ovfl))) 
                         | ((IData)(vlSelfRef.alu_tb__DOT__carry_o) 
                            != (IData)(__Vtask_alu_tb__DOT__check_alu__2__exp_carry))))) {
            VL_WRITEF_NX("[FAIL] Test #%0d (%@) | OP=%0# | A=0x%08x B=0x%08x\n       EXP: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n       GOT: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n",0,
                         32,vlSelfRef.alu_tb__DOT__total_tests,
                         -1,&(__Vtask_alu_tb__DOT__check_alu__2__test_name),
                         4,(IData)(__Vtask_alu_tb__DOT__check_alu__2__op),
                         32,__Vtask_alu_tb__DOT__check_alu__2__a,
                         32,__Vtask_alu_tb__DOT__check_alu__2__b,
                         32,__Vtask_alu_tb__DOT__check_alu__2__exp_res,
                         1,(IData)(__Vtask_alu_tb__DOT__check_alu__2__exp_z),
                         1,__Vtask_alu_tb__DOT__check_alu__2__exp_s,
                         1,(IData)(__Vtask_alu_tb__DOT__check_alu__2__exp_ovfl),
                         1,__Vtask_alu_tb__DOT__check_alu__2__exp_carry,
                         32,vlSelfRef.alu_tb__DOT__res_o,
                         1,(IData)(vlSelfRef.alu_tb__DOT__z_o),
                         1,(vlSelfRef.alu_tb__DOT__res_o 
                            >> 0x1fU),1,(IData)(vlSelfRef.alu_tb__DOT__ovfl_o),
                         1,vlSelfRef.alu_tb__DOT__carry_o);
            vlSelfRef.alu_tb__DOT__error_count = ((IData)(1U) 
                                                  + vlSelfRef.alu_tb__DOT__error_count);
        }
        __Vtask_alu_tb__DOT__check_alu__3__test_name = 
            std::string{"SRA Negative Sweep"};
        __Vtask_alu_tb__DOT__check_alu__3__b = alu_tb__DOT__unnamedblk1__DOT__unnamedblk5__DOT__sh;
        __Vtask_alu_tb__DOT__check_alu__3__a = 0x80000001U;
        __Vtask_alu_tb__DOT__check_alu__3__op = 7U;
        vlSelfRef.alu_tb__DOT__alu_op_i = __Vtask_alu_tb__DOT__check_alu__3__op;
        vlSelfRef.alu_tb__DOT__src1_i = __Vtask_alu_tb__DOT__check_alu__3__a;
        vlSelfRef.alu_tb__DOT__src2_i = __Vtask_alu_tb__DOT__check_alu__3__b;
        co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                             nullptr, 
                                             "tests/alu_tb.sv", 
                                             59);
        __Vtask_alu_tb__DOT__check_alu__3__exp_res = 0U;
        __Vtask_alu_tb__DOT__check_alu__3__exp_ovfl = 0U;
        __Vtask_alu_tb__DOT__check_alu__3__exp_carry = 0U;
        __Vtask_alu_tb__DOT__check_alu__3__shamt = 
            (0x1fU & __Vtask_alu_tb__DOT__check_alu__3__b);
        if ((8U & (IData)(__Vtask_alu_tb__DOT__check_alu__3__op))) {
            __Vtask_alu_tb__DOT__check_alu__3__exp_res 
                = ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__3__op))
                    ? __Vtask_alu_tb__DOT__check_alu__3__b
                    : ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__3__op))
                        ? __Vtask_alu_tb__DOT__check_alu__3__b
                        : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__3__op))
                            ? (__Vtask_alu_tb__DOT__check_alu__3__a 
                               & __Vtask_alu_tb__DOT__check_alu__3__b)
                            : (__Vtask_alu_tb__DOT__check_alu__3__a 
                               | __Vtask_alu_tb__DOT__check_alu__3__b))));
        } else if ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__3__op))) {
            __Vtask_alu_tb__DOT__check_alu__3__exp_res 
                = ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__3__op))
                    ? ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__3__op))
                        ? VL_SHIFTRS_III(32,32,5, __Vtask_alu_tb__DOT__check_alu__3__a, (IData)(__Vtask_alu_tb__DOT__check_alu__3__shamt))
                        : (__Vtask_alu_tb__DOT__check_alu__3__a 
                           >> (IData)(__Vtask_alu_tb__DOT__check_alu__3__shamt)))
                    : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__3__op))
                        ? (__Vtask_alu_tb__DOT__check_alu__3__a 
                           ^ __Vtask_alu_tb__DOT__check_alu__3__b)
                        : ((__Vtask_alu_tb__DOT__check_alu__3__a 
                            < __Vtask_alu_tb__DOT__check_alu__3__b)
                            ? 1U : 0U)));
        } else if ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__3__op))) {
            __Vtask_alu_tb__DOT__check_alu__3__exp_res 
                = ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__3__op))
                    ? (VL_LTS_III(32, __Vtask_alu_tb__DOT__check_alu__3__a, __Vtask_alu_tb__DOT__check_alu__3__b)
                        ? 1U : 0U) : (__Vtask_alu_tb__DOT__check_alu__3__a 
                                      << (IData)(__Vtask_alu_tb__DOT__check_alu__3__shamt)));
        } else if ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__3__op))) {
            __Vtask_alu_tb__DOT__check_alu__3__temp_arith 
                = (0x1ffffffffULL & (1ULL + ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__3__a)) 
                                             + (QData)((IData)(
                                                               (~ __Vtask_alu_tb__DOT__check_alu__3__b))))));
            __Vtask_alu_tb__DOT__check_alu__3__exp_res 
                = (IData)(__Vtask_alu_tb__DOT__check_alu__3__temp_arith);
            __Vtask_alu_tb__DOT__check_alu__3__exp_carry 
                = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__3__temp_arith 
                                 >> 0x20U)));
            __Vtask_alu_tb__DOT__check_alu__3__exp_ovfl 
                = (((__Vtask_alu_tb__DOT__check_alu__3__a 
                     >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__3__b 
                                   >> 0x1fU)) & ((__Vtask_alu_tb__DOT__check_alu__3__exp_res 
                                                  >> 0x1fU) 
                                                 != 
                                                 (__Vtask_alu_tb__DOT__check_alu__3__a 
                                                  >> 0x1fU)));
        } else {
            __Vtask_alu_tb__DOT__check_alu__3__temp_arith 
                = (0x1ffffffffULL & ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__3__a)) 
                                     + (QData)((IData)(__Vtask_alu_tb__DOT__check_alu__3__b))));
            __Vtask_alu_tb__DOT__check_alu__3__exp_res 
                = (IData)(__Vtask_alu_tb__DOT__check_alu__3__temp_arith);
            __Vtask_alu_tb__DOT__check_alu__3__exp_carry 
                = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__3__temp_arith 
                                 >> 0x20U)));
            __Vtask_alu_tb__DOT__check_alu__3__exp_ovfl 
                = (((__Vtask_alu_tb__DOT__check_alu__3__a 
                     >> 0x1fU) == (__Vtask_alu_tb__DOT__check_alu__3__b 
                                   >> 0x1fU)) & ((__Vtask_alu_tb__DOT__check_alu__3__exp_res 
                                                  >> 0x1fU) 
                                                 != 
                                                 (__Vtask_alu_tb__DOT__check_alu__3__a 
                                                  >> 0x1fU)));
        }
        __Vtask_alu_tb__DOT__check_alu__3__exp_z = 
            (0U == __Vtask_alu_tb__DOT__check_alu__3__exp_res);
        __Vtask_alu_tb__DOT__check_alu__3__exp_s = 
            (__Vtask_alu_tb__DOT__check_alu__3__exp_res 
             >> 0x1fU);
        vlSelfRef.alu_tb__DOT__total_tests = ((IData)(1U) 
                                              + vlSelfRef.alu_tb__DOT__total_tests);
        if (VL_UNLIKELY((((((vlSelfRef.alu_tb__DOT__res_o 
                             != __Vtask_alu_tb__DOT__check_alu__3__exp_res) 
                            | ((IData)(vlSelfRef.alu_tb__DOT__z_o) 
                               != (IData)(__Vtask_alu_tb__DOT__check_alu__3__exp_z))) 
                           | ((vlSelfRef.alu_tb__DOT__res_o 
                               >> 0x1fU) != (IData)(__Vtask_alu_tb__DOT__check_alu__3__exp_s))) 
                          | ((IData)(vlSelfRef.alu_tb__DOT__ovfl_o) 
                             != (IData)(__Vtask_alu_tb__DOT__check_alu__3__exp_ovfl))) 
                         | ((IData)(vlSelfRef.alu_tb__DOT__carry_o) 
                            != (IData)(__Vtask_alu_tb__DOT__check_alu__3__exp_carry))))) {
            VL_WRITEF_NX("[FAIL] Test #%0d (%@) | OP=%0# | A=0x%08x B=0x%08x\n       EXP: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n       GOT: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n",0,
                         32,vlSelfRef.alu_tb__DOT__total_tests,
                         -1,&(__Vtask_alu_tb__DOT__check_alu__3__test_name),
                         4,(IData)(__Vtask_alu_tb__DOT__check_alu__3__op),
                         32,__Vtask_alu_tb__DOT__check_alu__3__a,
                         32,__Vtask_alu_tb__DOT__check_alu__3__b,
                         32,__Vtask_alu_tb__DOT__check_alu__3__exp_res,
                         1,(IData)(__Vtask_alu_tb__DOT__check_alu__3__exp_z),
                         1,__Vtask_alu_tb__DOT__check_alu__3__exp_s,
                         1,(IData)(__Vtask_alu_tb__DOT__check_alu__3__exp_ovfl),
                         1,__Vtask_alu_tb__DOT__check_alu__3__exp_carry,
                         32,vlSelfRef.alu_tb__DOT__res_o,
                         1,(IData)(vlSelfRef.alu_tb__DOT__z_o),
                         1,(vlSelfRef.alu_tb__DOT__res_o 
                            >> 0x1fU),1,(IData)(vlSelfRef.alu_tb__DOT__ovfl_o),
                         1,vlSelfRef.alu_tb__DOT__carry_o);
            vlSelfRef.alu_tb__DOT__error_count = ((IData)(1U) 
                                                  + vlSelfRef.alu_tb__DOT__error_count);
        }
        __Vtask_alu_tb__DOT__check_alu__4__test_name = 
            std::string{"SRA Positive Sweep"};
        __Vtask_alu_tb__DOT__check_alu__4__b = alu_tb__DOT__unnamedblk1__DOT__unnamedblk5__DOT__sh;
        __Vtask_alu_tb__DOT__check_alu__4__a = 0x7fffffffU;
        __Vtask_alu_tb__DOT__check_alu__4__op = 7U;
        vlSelfRef.alu_tb__DOT__alu_op_i = __Vtask_alu_tb__DOT__check_alu__4__op;
        vlSelfRef.alu_tb__DOT__src1_i = __Vtask_alu_tb__DOT__check_alu__4__a;
        vlSelfRef.alu_tb__DOT__src2_i = __Vtask_alu_tb__DOT__check_alu__4__b;
        co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                             nullptr, 
                                             "tests/alu_tb.sv", 
                                             59);
        __Vtask_alu_tb__DOT__check_alu__4__exp_res = 0U;
        __Vtask_alu_tb__DOT__check_alu__4__exp_ovfl = 0U;
        __Vtask_alu_tb__DOT__check_alu__4__exp_carry = 0U;
        __Vtask_alu_tb__DOT__check_alu__4__shamt = 
            (0x1fU & __Vtask_alu_tb__DOT__check_alu__4__b);
        if ((8U & (IData)(__Vtask_alu_tb__DOT__check_alu__4__op))) {
            __Vtask_alu_tb__DOT__check_alu__4__exp_res 
                = ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__4__op))
                    ? __Vtask_alu_tb__DOT__check_alu__4__b
                    : ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__4__op))
                        ? __Vtask_alu_tb__DOT__check_alu__4__b
                        : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__4__op))
                            ? (__Vtask_alu_tb__DOT__check_alu__4__a 
                               & __Vtask_alu_tb__DOT__check_alu__4__b)
                            : (__Vtask_alu_tb__DOT__check_alu__4__a 
                               | __Vtask_alu_tb__DOT__check_alu__4__b))));
        } else if ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__4__op))) {
            __Vtask_alu_tb__DOT__check_alu__4__exp_res 
                = ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__4__op))
                    ? ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__4__op))
                        ? VL_SHIFTRS_III(32,32,5, __Vtask_alu_tb__DOT__check_alu__4__a, (IData)(__Vtask_alu_tb__DOT__check_alu__4__shamt))
                        : (__Vtask_alu_tb__DOT__check_alu__4__a 
                           >> (IData)(__Vtask_alu_tb__DOT__check_alu__4__shamt)))
                    : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__4__op))
                        ? (__Vtask_alu_tb__DOT__check_alu__4__a 
                           ^ __Vtask_alu_tb__DOT__check_alu__4__b)
                        : ((__Vtask_alu_tb__DOT__check_alu__4__a 
                            < __Vtask_alu_tb__DOT__check_alu__4__b)
                            ? 1U : 0U)));
        } else if ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__4__op))) {
            __Vtask_alu_tb__DOT__check_alu__4__exp_res 
                = ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__4__op))
                    ? (VL_LTS_III(32, __Vtask_alu_tb__DOT__check_alu__4__a, __Vtask_alu_tb__DOT__check_alu__4__b)
                        ? 1U : 0U) : (__Vtask_alu_tb__DOT__check_alu__4__a 
                                      << (IData)(__Vtask_alu_tb__DOT__check_alu__4__shamt)));
        } else if ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__4__op))) {
            __Vtask_alu_tb__DOT__check_alu__4__temp_arith 
                = (0x1ffffffffULL & (1ULL + ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__4__a)) 
                                             + (QData)((IData)(
                                                               (~ __Vtask_alu_tb__DOT__check_alu__4__b))))));
            __Vtask_alu_tb__DOT__check_alu__4__exp_res 
                = (IData)(__Vtask_alu_tb__DOT__check_alu__4__temp_arith);
            __Vtask_alu_tb__DOT__check_alu__4__exp_carry 
                = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__4__temp_arith 
                                 >> 0x20U)));
            __Vtask_alu_tb__DOT__check_alu__4__exp_ovfl 
                = (((__Vtask_alu_tb__DOT__check_alu__4__a 
                     >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__4__b 
                                   >> 0x1fU)) & ((__Vtask_alu_tb__DOT__check_alu__4__exp_res 
                                                  >> 0x1fU) 
                                                 != 
                                                 (__Vtask_alu_tb__DOT__check_alu__4__a 
                                                  >> 0x1fU)));
        } else {
            __Vtask_alu_tb__DOT__check_alu__4__temp_arith 
                = (0x1ffffffffULL & ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__4__a)) 
                                     + (QData)((IData)(__Vtask_alu_tb__DOT__check_alu__4__b))));
            __Vtask_alu_tb__DOT__check_alu__4__exp_res 
                = (IData)(__Vtask_alu_tb__DOT__check_alu__4__temp_arith);
            __Vtask_alu_tb__DOT__check_alu__4__exp_carry 
                = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__4__temp_arith 
                                 >> 0x20U)));
            __Vtask_alu_tb__DOT__check_alu__4__exp_ovfl 
                = (((__Vtask_alu_tb__DOT__check_alu__4__a 
                     >> 0x1fU) == (__Vtask_alu_tb__DOT__check_alu__4__b 
                                   >> 0x1fU)) & ((__Vtask_alu_tb__DOT__check_alu__4__exp_res 
                                                  >> 0x1fU) 
                                                 != 
                                                 (__Vtask_alu_tb__DOT__check_alu__4__a 
                                                  >> 0x1fU)));
        }
        __Vtask_alu_tb__DOT__check_alu__4__exp_z = 
            (0U == __Vtask_alu_tb__DOT__check_alu__4__exp_res);
        __Vtask_alu_tb__DOT__check_alu__4__exp_s = 
            (__Vtask_alu_tb__DOT__check_alu__4__exp_res 
             >> 0x1fU);
        vlSelfRef.alu_tb__DOT__total_tests = ((IData)(1U) 
                                              + vlSelfRef.alu_tb__DOT__total_tests);
        if (VL_UNLIKELY((((((vlSelfRef.alu_tb__DOT__res_o 
                             != __Vtask_alu_tb__DOT__check_alu__4__exp_res) 
                            | ((IData)(vlSelfRef.alu_tb__DOT__z_o) 
                               != (IData)(__Vtask_alu_tb__DOT__check_alu__4__exp_z))) 
                           | ((vlSelfRef.alu_tb__DOT__res_o 
                               >> 0x1fU) != (IData)(__Vtask_alu_tb__DOT__check_alu__4__exp_s))) 
                          | ((IData)(vlSelfRef.alu_tb__DOT__ovfl_o) 
                             != (IData)(__Vtask_alu_tb__DOT__check_alu__4__exp_ovfl))) 
                         | ((IData)(vlSelfRef.alu_tb__DOT__carry_o) 
                            != (IData)(__Vtask_alu_tb__DOT__check_alu__4__exp_carry))))) {
            VL_WRITEF_NX("[FAIL] Test #%0d (%@) | OP=%0# | A=0x%08x B=0x%08x\n       EXP: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n       GOT: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n",0,
                         32,vlSelfRef.alu_tb__DOT__total_tests,
                         -1,&(__Vtask_alu_tb__DOT__check_alu__4__test_name),
                         4,(IData)(__Vtask_alu_tb__DOT__check_alu__4__op),
                         32,__Vtask_alu_tb__DOT__check_alu__4__a,
                         32,__Vtask_alu_tb__DOT__check_alu__4__b,
                         32,__Vtask_alu_tb__DOT__check_alu__4__exp_res,
                         1,(IData)(__Vtask_alu_tb__DOT__check_alu__4__exp_z),
                         1,__Vtask_alu_tb__DOT__check_alu__4__exp_s,
                         1,(IData)(__Vtask_alu_tb__DOT__check_alu__4__exp_ovfl),
                         1,__Vtask_alu_tb__DOT__check_alu__4__exp_carry,
                         32,vlSelfRef.alu_tb__DOT__res_o,
                         1,(IData)(vlSelfRef.alu_tb__DOT__z_o),
                         1,(vlSelfRef.alu_tb__DOT__res_o 
                            >> 0x1fU),1,(IData)(vlSelfRef.alu_tb__DOT__ovfl_o),
                         1,vlSelfRef.alu_tb__DOT__carry_o);
            vlSelfRef.alu_tb__DOT__error_count = ((IData)(1U) 
                                                  + vlSelfRef.alu_tb__DOT__error_count);
        }
        alu_tb__DOT__unnamedblk1__DOT__unnamedblk5__DOT__sh 
            = ((IData)(1U) + alu_tb__DOT__unnamedblk1__DOT__unnamedblk5__DOT__sh);
    }
    __Vtask_alu_tb__DOT__check_alu__5__test_name = 
        std::string{"Default LUI Pass-through"};
    __Vtask_alu_tb__DOT__check_alu__5__b = 0x12345678U;
    __Vtask_alu_tb__DOT__check_alu__5__a = 0xdeadbeefU;
    __Vtask_alu_tb__DOT__check_alu__5__op = 0xfU;
    vlSelfRef.alu_tb__DOT__alu_op_i = __Vtask_alu_tb__DOT__check_alu__5__op;
    vlSelfRef.alu_tb__DOT__src1_i = __Vtask_alu_tb__DOT__check_alu__5__a;
    vlSelfRef.alu_tb__DOT__src2_i = __Vtask_alu_tb__DOT__check_alu__5__b;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "tests/alu_tb.sv", 
                                         59);
    __Vtask_alu_tb__DOT__check_alu__5__exp_res = 0U;
    __Vtask_alu_tb__DOT__check_alu__5__exp_ovfl = 0U;
    __Vtask_alu_tb__DOT__check_alu__5__exp_carry = 0U;
    __Vtask_alu_tb__DOT__check_alu__5__shamt = (0x1fU 
                                                & __Vtask_alu_tb__DOT__check_alu__5__b);
    if ((8U & (IData)(__Vtask_alu_tb__DOT__check_alu__5__op))) {
        __Vtask_alu_tb__DOT__check_alu__5__exp_res 
            = ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__5__op))
                ? __Vtask_alu_tb__DOT__check_alu__5__b
                : ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__5__op))
                    ? __Vtask_alu_tb__DOT__check_alu__5__b
                    : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__5__op))
                        ? (__Vtask_alu_tb__DOT__check_alu__5__a 
                           & __Vtask_alu_tb__DOT__check_alu__5__b)
                        : (__Vtask_alu_tb__DOT__check_alu__5__a 
                           | __Vtask_alu_tb__DOT__check_alu__5__b))));
    } else if ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__5__op))) {
        __Vtask_alu_tb__DOT__check_alu__5__exp_res 
            = ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__5__op))
                ? ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__5__op))
                    ? VL_SHIFTRS_III(32,32,5, __Vtask_alu_tb__DOT__check_alu__5__a, (IData)(__Vtask_alu_tb__DOT__check_alu__5__shamt))
                    : (__Vtask_alu_tb__DOT__check_alu__5__a 
                       >> (IData)(__Vtask_alu_tb__DOT__check_alu__5__shamt)))
                : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__5__op))
                    ? (__Vtask_alu_tb__DOT__check_alu__5__a 
                       ^ __Vtask_alu_tb__DOT__check_alu__5__b)
                    : ((__Vtask_alu_tb__DOT__check_alu__5__a 
                        < __Vtask_alu_tb__DOT__check_alu__5__b)
                        ? 1U : 0U)));
    } else if ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__5__op))) {
        __Vtask_alu_tb__DOT__check_alu__5__exp_res 
            = ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__5__op))
                ? (VL_LTS_III(32, __Vtask_alu_tb__DOT__check_alu__5__a, __Vtask_alu_tb__DOT__check_alu__5__b)
                    ? 1U : 0U) : (__Vtask_alu_tb__DOT__check_alu__5__a 
                                  << (IData)(__Vtask_alu_tb__DOT__check_alu__5__shamt)));
    } else if ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__5__op))) {
        __Vtask_alu_tb__DOT__check_alu__5__temp_arith 
            = (0x1ffffffffULL & (1ULL + ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__5__a)) 
                                         + (QData)((IData)(
                                                           (~ __Vtask_alu_tb__DOT__check_alu__5__b))))));
        __Vtask_alu_tb__DOT__check_alu__5__exp_res 
            = (IData)(__Vtask_alu_tb__DOT__check_alu__5__temp_arith);
        __Vtask_alu_tb__DOT__check_alu__5__exp_carry 
            = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__5__temp_arith 
                             >> 0x20U)));
        __Vtask_alu_tb__DOT__check_alu__5__exp_ovfl 
            = (((__Vtask_alu_tb__DOT__check_alu__5__a 
                 >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__5__b 
                               >> 0x1fU)) & ((__Vtask_alu_tb__DOT__check_alu__5__exp_res 
                                              >> 0x1fU) 
                                             != (__Vtask_alu_tb__DOT__check_alu__5__a 
                                                 >> 0x1fU)));
    } else {
        __Vtask_alu_tb__DOT__check_alu__5__temp_arith 
            = (0x1ffffffffULL & ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__5__a)) 
                                 + (QData)((IData)(__Vtask_alu_tb__DOT__check_alu__5__b))));
        __Vtask_alu_tb__DOT__check_alu__5__exp_res 
            = (IData)(__Vtask_alu_tb__DOT__check_alu__5__temp_arith);
        __Vtask_alu_tb__DOT__check_alu__5__exp_carry 
            = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__5__temp_arith 
                             >> 0x20U)));
        __Vtask_alu_tb__DOT__check_alu__5__exp_ovfl 
            = (((__Vtask_alu_tb__DOT__check_alu__5__a 
                 >> 0x1fU) == (__Vtask_alu_tb__DOT__check_alu__5__b 
                               >> 0x1fU)) & ((__Vtask_alu_tb__DOT__check_alu__5__exp_res 
                                              >> 0x1fU) 
                                             != (__Vtask_alu_tb__DOT__check_alu__5__a 
                                                 >> 0x1fU)));
    }
    __Vtask_alu_tb__DOT__check_alu__5__exp_z = (0U 
                                                == __Vtask_alu_tb__DOT__check_alu__5__exp_res);
    __Vtask_alu_tb__DOT__check_alu__5__exp_s = (__Vtask_alu_tb__DOT__check_alu__5__exp_res 
                                                >> 0x1fU);
    vlSelfRef.alu_tb__DOT__total_tests = ((IData)(1U) 
                                          + vlSelfRef.alu_tb__DOT__total_tests);
    if (VL_UNLIKELY((((((vlSelfRef.alu_tb__DOT__res_o 
                         != __Vtask_alu_tb__DOT__check_alu__5__exp_res) 
                        | ((IData)(vlSelfRef.alu_tb__DOT__z_o) 
                           != (IData)(__Vtask_alu_tb__DOT__check_alu__5__exp_z))) 
                       | ((vlSelfRef.alu_tb__DOT__res_o 
                           >> 0x1fU) != (IData)(__Vtask_alu_tb__DOT__check_alu__5__exp_s))) 
                      | ((IData)(vlSelfRef.alu_tb__DOT__ovfl_o) 
                         != (IData)(__Vtask_alu_tb__DOT__check_alu__5__exp_ovfl))) 
                     | ((IData)(vlSelfRef.alu_tb__DOT__carry_o) 
                        != (IData)(__Vtask_alu_tb__DOT__check_alu__5__exp_carry))))) {
        VL_WRITEF_NX("[FAIL] Test #%0d (%@) | OP=%0# | A=0x%08x B=0x%08x\n       EXP: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n       GOT: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n",0,
                     32,vlSelfRef.alu_tb__DOT__total_tests,
                     -1,&(__Vtask_alu_tb__DOT__check_alu__5__test_name),
                     4,(IData)(__Vtask_alu_tb__DOT__check_alu__5__op),
                     32,__Vtask_alu_tb__DOT__check_alu__5__a,
                     32,__Vtask_alu_tb__DOT__check_alu__5__b,
                     32,__Vtask_alu_tb__DOT__check_alu__5__exp_res,
                     1,(IData)(__Vtask_alu_tb__DOT__check_alu__5__exp_z),
                     1,__Vtask_alu_tb__DOT__check_alu__5__exp_s,
                     1,(IData)(__Vtask_alu_tb__DOT__check_alu__5__exp_ovfl),
                     1,__Vtask_alu_tb__DOT__check_alu__5__exp_carry,
                     32,vlSelfRef.alu_tb__DOT__res_o,
                     1,(IData)(vlSelfRef.alu_tb__DOT__z_o),
                     1,(vlSelfRef.alu_tb__DOT__res_o 
                        >> 0x1fU),1,(IData)(vlSelfRef.alu_tb__DOT__ovfl_o),
                     1,vlSelfRef.alu_tb__DOT__carry_o);
        vlSelfRef.alu_tb__DOT__error_count = ((IData)(1U) 
                                              + vlSelfRef.alu_tb__DOT__error_count);
    }
    __Vtask_alu_tb__DOT__check_alu__6__test_name = 
        std::string{"Default Zero Flag Check"};
    __Vtask_alu_tb__DOT__check_alu__6__b = 0U;
    __Vtask_alu_tb__DOT__check_alu__6__a = 0xffffffffU;
    __Vtask_alu_tb__DOT__check_alu__6__op = 0xfU;
    vlSelfRef.alu_tb__DOT__alu_op_i = __Vtask_alu_tb__DOT__check_alu__6__op;
    vlSelfRef.alu_tb__DOT__src1_i = __Vtask_alu_tb__DOT__check_alu__6__a;
    vlSelfRef.alu_tb__DOT__src2_i = __Vtask_alu_tb__DOT__check_alu__6__b;
    co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                         nullptr, "tests/alu_tb.sv", 
                                         59);
    __Vtask_alu_tb__DOT__check_alu__6__exp_res = 0U;
    __Vtask_alu_tb__DOT__check_alu__6__exp_ovfl = 0U;
    __Vtask_alu_tb__DOT__check_alu__6__exp_carry = 0U;
    __Vtask_alu_tb__DOT__check_alu__6__shamt = (0x1fU 
                                                & __Vtask_alu_tb__DOT__check_alu__6__b);
    if ((8U & (IData)(__Vtask_alu_tb__DOT__check_alu__6__op))) {
        __Vtask_alu_tb__DOT__check_alu__6__exp_res 
            = ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__6__op))
                ? __Vtask_alu_tb__DOT__check_alu__6__b
                : ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__6__op))
                    ? __Vtask_alu_tb__DOT__check_alu__6__b
                    : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__6__op))
                        ? (__Vtask_alu_tb__DOT__check_alu__6__a 
                           & __Vtask_alu_tb__DOT__check_alu__6__b)
                        : (__Vtask_alu_tb__DOT__check_alu__6__a 
                           | __Vtask_alu_tb__DOT__check_alu__6__b))));
    } else if ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__6__op))) {
        __Vtask_alu_tb__DOT__check_alu__6__exp_res 
            = ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__6__op))
                ? ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__6__op))
                    ? VL_SHIFTRS_III(32,32,5, __Vtask_alu_tb__DOT__check_alu__6__a, (IData)(__Vtask_alu_tb__DOT__check_alu__6__shamt))
                    : (__Vtask_alu_tb__DOT__check_alu__6__a 
                       >> (IData)(__Vtask_alu_tb__DOT__check_alu__6__shamt)))
                : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__6__op))
                    ? (__Vtask_alu_tb__DOT__check_alu__6__a 
                       ^ __Vtask_alu_tb__DOT__check_alu__6__b)
                    : ((__Vtask_alu_tb__DOT__check_alu__6__a 
                        < __Vtask_alu_tb__DOT__check_alu__6__b)
                        ? 1U : 0U)));
    } else if ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__6__op))) {
        __Vtask_alu_tb__DOT__check_alu__6__exp_res 
            = ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__6__op))
                ? (VL_LTS_III(32, __Vtask_alu_tb__DOT__check_alu__6__a, __Vtask_alu_tb__DOT__check_alu__6__b)
                    ? 1U : 0U) : (__Vtask_alu_tb__DOT__check_alu__6__a 
                                  << (IData)(__Vtask_alu_tb__DOT__check_alu__6__shamt)));
    } else if ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__6__op))) {
        __Vtask_alu_tb__DOT__check_alu__6__temp_arith 
            = (0x1ffffffffULL & (1ULL + ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__6__a)) 
                                         + (QData)((IData)(
                                                           (~ __Vtask_alu_tb__DOT__check_alu__6__b))))));
        __Vtask_alu_tb__DOT__check_alu__6__exp_res 
            = (IData)(__Vtask_alu_tb__DOT__check_alu__6__temp_arith);
        __Vtask_alu_tb__DOT__check_alu__6__exp_carry 
            = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__6__temp_arith 
                             >> 0x20U)));
        __Vtask_alu_tb__DOT__check_alu__6__exp_ovfl 
            = (((__Vtask_alu_tb__DOT__check_alu__6__a 
                 >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__6__b 
                               >> 0x1fU)) & ((__Vtask_alu_tb__DOT__check_alu__6__exp_res 
                                              >> 0x1fU) 
                                             != (__Vtask_alu_tb__DOT__check_alu__6__a 
                                                 >> 0x1fU)));
    } else {
        __Vtask_alu_tb__DOT__check_alu__6__temp_arith 
            = (0x1ffffffffULL & ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__6__a)) 
                                 + (QData)((IData)(__Vtask_alu_tb__DOT__check_alu__6__b))));
        __Vtask_alu_tb__DOT__check_alu__6__exp_res 
            = (IData)(__Vtask_alu_tb__DOT__check_alu__6__temp_arith);
        __Vtask_alu_tb__DOT__check_alu__6__exp_carry 
            = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__6__temp_arith 
                             >> 0x20U)));
        __Vtask_alu_tb__DOT__check_alu__6__exp_ovfl 
            = (((__Vtask_alu_tb__DOT__check_alu__6__a 
                 >> 0x1fU) == (__Vtask_alu_tb__DOT__check_alu__6__b 
                               >> 0x1fU)) & ((__Vtask_alu_tb__DOT__check_alu__6__exp_res 
                                              >> 0x1fU) 
                                             != (__Vtask_alu_tb__DOT__check_alu__6__a 
                                                 >> 0x1fU)));
    }
    __Vtask_alu_tb__DOT__check_alu__6__exp_z = (0U 
                                                == __Vtask_alu_tb__DOT__check_alu__6__exp_res);
    __Vtask_alu_tb__DOT__check_alu__6__exp_s = (__Vtask_alu_tb__DOT__check_alu__6__exp_res 
                                                >> 0x1fU);
    vlSelfRef.alu_tb__DOT__total_tests = ((IData)(1U) 
                                          + vlSelfRef.alu_tb__DOT__total_tests);
    if (VL_UNLIKELY((((((vlSelfRef.alu_tb__DOT__res_o 
                         != __Vtask_alu_tb__DOT__check_alu__6__exp_res) 
                        | ((IData)(vlSelfRef.alu_tb__DOT__z_o) 
                           != (IData)(__Vtask_alu_tb__DOT__check_alu__6__exp_z))) 
                       | ((vlSelfRef.alu_tb__DOT__res_o 
                           >> 0x1fU) != (IData)(__Vtask_alu_tb__DOT__check_alu__6__exp_s))) 
                      | ((IData)(vlSelfRef.alu_tb__DOT__ovfl_o) 
                         != (IData)(__Vtask_alu_tb__DOT__check_alu__6__exp_ovfl))) 
                     | ((IData)(vlSelfRef.alu_tb__DOT__carry_o) 
                        != (IData)(__Vtask_alu_tb__DOT__check_alu__6__exp_carry))))) {
        VL_WRITEF_NX("[FAIL] Test #%0d (%@) | OP=%0# | A=0x%08x B=0x%08x\n       EXP: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n       GOT: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n",0,
                     32,vlSelfRef.alu_tb__DOT__total_tests,
                     -1,&(__Vtask_alu_tb__DOT__check_alu__6__test_name),
                     4,(IData)(__Vtask_alu_tb__DOT__check_alu__6__op),
                     32,__Vtask_alu_tb__DOT__check_alu__6__a,
                     32,__Vtask_alu_tb__DOT__check_alu__6__b,
                     32,__Vtask_alu_tb__DOT__check_alu__6__exp_res,
                     1,(IData)(__Vtask_alu_tb__DOT__check_alu__6__exp_z),
                     1,__Vtask_alu_tb__DOT__check_alu__6__exp_s,
                     1,(IData)(__Vtask_alu_tb__DOT__check_alu__6__exp_ovfl),
                     1,__Vtask_alu_tb__DOT__check_alu__6__exp_carry,
                     32,vlSelfRef.alu_tb__DOT__res_o,
                     1,(IData)(vlSelfRef.alu_tb__DOT__z_o),
                     1,(vlSelfRef.alu_tb__DOT__res_o 
                        >> 0x1fU),1,(IData)(vlSelfRef.alu_tb__DOT__ovfl_o),
                     1,vlSelfRef.alu_tb__DOT__carry_o);
        vlSelfRef.alu_tb__DOT__error_count = ((IData)(1U) 
                                              + vlSelfRef.alu_tb__DOT__error_count);
    }
    alu_tb__DOT__unnamedblk1__DOT__unnamedblk6__DOT__r = 0U;
    while (VL_GTS_III(32, 0x1388U, alu_tb__DOT__unnamedblk1__DOT__unnamedblk6__DOT__r)) {
        vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__unnamedblk6__DOT__unnamedblk7__DOT__rand_op 
            = ((9U >= (0xfU & VL_URANDOM_RANGE_I(0U, 9U)))
                ? vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__all_ops
               [(0xfU & VL_URANDOM_RANGE_I(0U, 9U))]
                : 0U);
        vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__unnamedblk6__DOT__unnamedblk7__DOT__rand_a 
            = VL_RANDOM_I();
        vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__unnamedblk6__DOT__unnamedblk7__DOT__rand_b 
            = ((0U != VL_URANDOM_RANGE_I(0U, 1U)) ? 
               VL_RANDOM_I() : VL_EXTEND_II(32,5, (0x1fU 
                                                   & VL_URANDOM_RANGE_I(0U, 0x1fU))));
        __Vtask_alu_tb__DOT__check_alu__7__test_name = 
            std::string{"Random Fuzz"};
        __Vtask_alu_tb__DOT__check_alu__7__b = vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__unnamedblk6__DOT__unnamedblk7__DOT__rand_b;
        __Vtask_alu_tb__DOT__check_alu__7__a = vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__unnamedblk6__DOT__unnamedblk7__DOT__rand_a;
        __Vtask_alu_tb__DOT__check_alu__7__op = vlSelfRef.alu_tb__DOT__unnamedblk1__DOT__unnamedblk6__DOT__unnamedblk7__DOT__rand_op;
        vlSelfRef.alu_tb__DOT__alu_op_i = __Vtask_alu_tb__DOT__check_alu__7__op;
        vlSelfRef.alu_tb__DOT__src1_i = __Vtask_alu_tb__DOT__check_alu__7__a;
        vlSelfRef.alu_tb__DOT__src2_i = __Vtask_alu_tb__DOT__check_alu__7__b;
        co_await vlSelfRef.__VdlySched.delay(0x3e8ULL, 
                                             nullptr, 
                                             "tests/alu_tb.sv", 
                                             59);
        __Vtask_alu_tb__DOT__check_alu__7__exp_res = 0U;
        __Vtask_alu_tb__DOT__check_alu__7__exp_ovfl = 0U;
        __Vtask_alu_tb__DOT__check_alu__7__exp_carry = 0U;
        __Vtask_alu_tb__DOT__check_alu__7__shamt = 
            (0x1fU & __Vtask_alu_tb__DOT__check_alu__7__b);
        if ((8U & (IData)(__Vtask_alu_tb__DOT__check_alu__7__op))) {
            __Vtask_alu_tb__DOT__check_alu__7__exp_res 
                = ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__7__op))
                    ? __Vtask_alu_tb__DOT__check_alu__7__b
                    : ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__7__op))
                        ? __Vtask_alu_tb__DOT__check_alu__7__b
                        : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__7__op))
                            ? (__Vtask_alu_tb__DOT__check_alu__7__a 
                               & __Vtask_alu_tb__DOT__check_alu__7__b)
                            : (__Vtask_alu_tb__DOT__check_alu__7__a 
                               | __Vtask_alu_tb__DOT__check_alu__7__b))));
        } else if ((4U & (IData)(__Vtask_alu_tb__DOT__check_alu__7__op))) {
            __Vtask_alu_tb__DOT__check_alu__7__exp_res 
                = ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__7__op))
                    ? ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__7__op))
                        ? VL_SHIFTRS_III(32,32,5, __Vtask_alu_tb__DOT__check_alu__7__a, (IData)(__Vtask_alu_tb__DOT__check_alu__7__shamt))
                        : (__Vtask_alu_tb__DOT__check_alu__7__a 
                           >> (IData)(__Vtask_alu_tb__DOT__check_alu__7__shamt)))
                    : ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__7__op))
                        ? (__Vtask_alu_tb__DOT__check_alu__7__a 
                           ^ __Vtask_alu_tb__DOT__check_alu__7__b)
                        : ((__Vtask_alu_tb__DOT__check_alu__7__a 
                            < __Vtask_alu_tb__DOT__check_alu__7__b)
                            ? 1U : 0U)));
        } else if ((2U & (IData)(__Vtask_alu_tb__DOT__check_alu__7__op))) {
            __Vtask_alu_tb__DOT__check_alu__7__exp_res 
                = ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__7__op))
                    ? (VL_LTS_III(32, __Vtask_alu_tb__DOT__check_alu__7__a, __Vtask_alu_tb__DOT__check_alu__7__b)
                        ? 1U : 0U) : (__Vtask_alu_tb__DOT__check_alu__7__a 
                                      << (IData)(__Vtask_alu_tb__DOT__check_alu__7__shamt)));
        } else if ((1U & (IData)(__Vtask_alu_tb__DOT__check_alu__7__op))) {
            __Vtask_alu_tb__DOT__check_alu__7__temp_arith 
                = (0x1ffffffffULL & (1ULL + ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__7__a)) 
                                             + (QData)((IData)(
                                                               (~ __Vtask_alu_tb__DOT__check_alu__7__b))))));
            __Vtask_alu_tb__DOT__check_alu__7__exp_res 
                = (IData)(__Vtask_alu_tb__DOT__check_alu__7__temp_arith);
            __Vtask_alu_tb__DOT__check_alu__7__exp_carry 
                = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__7__temp_arith 
                                 >> 0x20U)));
            __Vtask_alu_tb__DOT__check_alu__7__exp_ovfl 
                = (((__Vtask_alu_tb__DOT__check_alu__7__a 
                     >> 0x1fU) != (__Vtask_alu_tb__DOT__check_alu__7__b 
                                   >> 0x1fU)) & ((__Vtask_alu_tb__DOT__check_alu__7__exp_res 
                                                  >> 0x1fU) 
                                                 != 
                                                 (__Vtask_alu_tb__DOT__check_alu__7__a 
                                                  >> 0x1fU)));
        } else {
            __Vtask_alu_tb__DOT__check_alu__7__temp_arith 
                = (0x1ffffffffULL & ((QData)((IData)(__Vtask_alu_tb__DOT__check_alu__7__a)) 
                                     + (QData)((IData)(__Vtask_alu_tb__DOT__check_alu__7__b))));
            __Vtask_alu_tb__DOT__check_alu__7__exp_res 
                = (IData)(__Vtask_alu_tb__DOT__check_alu__7__temp_arith);
            __Vtask_alu_tb__DOT__check_alu__7__exp_carry 
                = (1U & (IData)((__Vtask_alu_tb__DOT__check_alu__7__temp_arith 
                                 >> 0x20U)));
            __Vtask_alu_tb__DOT__check_alu__7__exp_ovfl 
                = (((__Vtask_alu_tb__DOT__check_alu__7__a 
                     >> 0x1fU) == (__Vtask_alu_tb__DOT__check_alu__7__b 
                                   >> 0x1fU)) & ((__Vtask_alu_tb__DOT__check_alu__7__exp_res 
                                                  >> 0x1fU) 
                                                 != 
                                                 (__Vtask_alu_tb__DOT__check_alu__7__a 
                                                  >> 0x1fU)));
        }
        __Vtask_alu_tb__DOT__check_alu__7__exp_z = 
            (0U == __Vtask_alu_tb__DOT__check_alu__7__exp_res);
        __Vtask_alu_tb__DOT__check_alu__7__exp_s = 
            (__Vtask_alu_tb__DOT__check_alu__7__exp_res 
             >> 0x1fU);
        vlSelfRef.alu_tb__DOT__total_tests = ((IData)(1U) 
                                              + vlSelfRef.alu_tb__DOT__total_tests);
        if (VL_UNLIKELY((((((vlSelfRef.alu_tb__DOT__res_o 
                             != __Vtask_alu_tb__DOT__check_alu__7__exp_res) 
                            | ((IData)(vlSelfRef.alu_tb__DOT__z_o) 
                               != (IData)(__Vtask_alu_tb__DOT__check_alu__7__exp_z))) 
                           | ((vlSelfRef.alu_tb__DOT__res_o 
                               >> 0x1fU) != (IData)(__Vtask_alu_tb__DOT__check_alu__7__exp_s))) 
                          | ((IData)(vlSelfRef.alu_tb__DOT__ovfl_o) 
                             != (IData)(__Vtask_alu_tb__DOT__check_alu__7__exp_ovfl))) 
                         | ((IData)(vlSelfRef.alu_tb__DOT__carry_o) 
                            != (IData)(__Vtask_alu_tb__DOT__check_alu__7__exp_carry))))) {
            VL_WRITEF_NX("[FAIL] Test #%0d (%@) | OP=%0# | A=0x%08x B=0x%08x\n       EXP: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n       GOT: res=0x%08x z=%b s=%b ovfl=%b carry=%b\n",0,
                         32,vlSelfRef.alu_tb__DOT__total_tests,
                         -1,&(__Vtask_alu_tb__DOT__check_alu__7__test_name),
                         4,(IData)(__Vtask_alu_tb__DOT__check_alu__7__op),
                         32,__Vtask_alu_tb__DOT__check_alu__7__a,
                         32,__Vtask_alu_tb__DOT__check_alu__7__b,
                         32,__Vtask_alu_tb__DOT__check_alu__7__exp_res,
                         1,(IData)(__Vtask_alu_tb__DOT__check_alu__7__exp_z),
                         1,__Vtask_alu_tb__DOT__check_alu__7__exp_s,
                         1,(IData)(__Vtask_alu_tb__DOT__check_alu__7__exp_ovfl),
                         1,__Vtask_alu_tb__DOT__check_alu__7__exp_carry,
                         32,vlSelfRef.alu_tb__DOT__res_o,
                         1,(IData)(vlSelfRef.alu_tb__DOT__z_o),
                         1,(vlSelfRef.alu_tb__DOT__res_o 
                            >> 0x1fU),1,(IData)(vlSelfRef.alu_tb__DOT__ovfl_o),
                         1,vlSelfRef.alu_tb__DOT__carry_o);
            vlSelfRef.alu_tb__DOT__error_count = ((IData)(1U) 
                                                  + vlSelfRef.alu_tb__DOT__error_count);
        }
        alu_tb__DOT__unnamedblk1__DOT__unnamedblk6__DOT__r 
            = ((IData)(1U) + alu_tb__DOT__unnamedblk1__DOT__unnamedblk6__DOT__r);
    }
    VL_WRITEF_NX("=========================================================\n",0);
    if ((0U == vlSelfRef.alu_tb__DOT__error_count)) {
        VL_WRITEF_NX(" [PASS] ALL %0d TESTS PASSED WITH 0 ERRORS!\n",0,
                     32,vlSelfRef.alu_tb__DOT__total_tests);
    } else {
        VL_WRITEF_NX(" [FAIL] %0d / %0d TESTS FAILED!\n",0,
                     32,vlSelfRef.alu_tb__DOT__error_count,
                     32,vlSelfRef.alu_tb__DOT__total_tests);
    }
    VL_WRITEF_NX("=========================================================\n",0);
    if (VL_UNLIKELY((0U != vlSelfRef.alu_tb__DOT__error_count))) {
        VL_WRITEF_NX("[%0t] %%Fatal: alu_tb.sv:186: Assertion failed in %Nalu_tb.unnamedblk1\n",0,
                     64,VL_TIME_UNITED_Q(1000),-9,vlSymsp->name());
        VL_STOP_MT("tests/alu_tb.sv", 186, "", false);
    }
    VL_FINISH_MT("tests/alu_tb.sv", 187, "");
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Valu_tb___024root___dump_triggers__act(Valu_tb___024root* vlSelf);
#endif  // VL_DEBUG

void Valu_tb___024root___eval_triggers__act(Valu_tb___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Valu_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Valu_tb___024root___eval_triggers__act\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VactTriggered.set(0U, vlSelfRef.__VdlySched.awaitingCurrentTime());
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Valu_tb___024root___dump_triggers__act(vlSelf);
    }
#endif
}
