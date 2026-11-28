// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Valu_tb.h for the primary calling header

#include "Valu_tb__pch.h"
#include "Valu_tb___024root.h"

VlCoroutine Valu_tb___024root___eval_initial__TOP__Vtiming__0(Valu_tb___024root* vlSelf);

void Valu_tb___024root___eval_initial(Valu_tb___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Valu_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Valu_tb___024root___eval_initial\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Valu_tb___024root___eval_initial__TOP__Vtiming__0(vlSelf);
}

void Valu_tb___024root___act_sequent__TOP__0(Valu_tb___024root* vlSelf);

void Valu_tb___024root___eval_act(Valu_tb___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Valu_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Valu_tb___024root___eval_act\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VactTriggered.word(0U))) {
        Valu_tb___024root___act_sequent__TOP__0(vlSelf);
    }
}

VL_INLINE_OPT void Valu_tb___024root___act_sequent__TOP__0(Valu_tb___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Valu_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Valu_tb___024root___act_sequent__TOP__0\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ alu_tb__DOT__dut__DOT__is_sub;
    alu_tb__DOT__dut__DOT__is_sub = 0;
    IData/*31:0*/ alu_tb__DOT__dut__DOT__operand_b;
    alu_tb__DOT__dut__DOT__operand_b = 0;
    QData/*32:0*/ alu_tb__DOT__dut__DOT__arith_res;
    alu_tb__DOT__dut__DOT__arith_res = 0;
    CData/*0:0*/ alu_tb__DOT__dut__DOT__ovfl_flag;
    alu_tb__DOT__dut__DOT__ovfl_flag = 0;
    IData/*31:0*/ alu_tb__DOT__dut__DOT__shift_res;
    alu_tb__DOT__dut__DOT__shift_res = 0;
    QData/*32:0*/ alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31;
    alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 = 0;
    // Body
    alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
        = (0x1ffffffffULL & VL_SHIFTRS_QQI(33,33,5, 
                                           (((QData)((IData)(
                                                             ((7U 
                                                               == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i)) 
                                                              & (vlSelfRef.alu_tb__DOT__src1_i 
                                                                 >> 0x1fU)))) 
                                             << 0x20U) 
                                            | (QData)((IData)(
                                                              ((((((((2U 
                                                                      == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                      ? vlSelfRef.alu_tb__DOT__src1_i
                                                                      : 
                                                                     (vlSelfRef.alu_tb__DOT__src1_i 
                                                                      >> 0x1fU)) 
                                                                    << 0x1fU) 
                                                                   | (0x40000000U 
                                                                      & (((2U 
                                                                           == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                           ? 
                                                                          (vlSelfRef.alu_tb__DOT__src1_i 
                                                                           >> 1U)
                                                                           : 
                                                                          (vlSelfRef.alu_tb__DOT__src1_i 
                                                                           >> 0x1eU)) 
                                                                         << 0x1eU))) 
                                                                  | ((0x20000000U 
                                                                      & (((2U 
                                                                           == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                           ? 
                                                                          (vlSelfRef.alu_tb__DOT__src1_i 
                                                                           >> 2U)
                                                                           : 
                                                                          (vlSelfRef.alu_tb__DOT__src1_i 
                                                                           >> 0x1dU)) 
                                                                         << 0x1dU)) 
                                                                     | (0x10000000U 
                                                                        & (((2U 
                                                                             == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                             ? 
                                                                            (vlSelfRef.alu_tb__DOT__src1_i 
                                                                             >> 3U)
                                                                             : 
                                                                            (vlSelfRef.alu_tb__DOT__src1_i 
                                                                             >> 0x1cU)) 
                                                                           << 0x1cU)))) 
                                                                 | (((0x8000000U 
                                                                      & (((2U 
                                                                           == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                           ? 
                                                                          (vlSelfRef.alu_tb__DOT__src1_i 
                                                                           >> 4U)
                                                                           : 
                                                                          (vlSelfRef.alu_tb__DOT__src1_i 
                                                                           >> 0x1bU)) 
                                                                         << 0x1bU)) 
                                                                     | (0x4000000U 
                                                                        & (((2U 
                                                                             == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                             ? 
                                                                            (vlSelfRef.alu_tb__DOT__src1_i 
                                                                             >> 5U)
                                                                             : 
                                                                            (vlSelfRef.alu_tb__DOT__src1_i 
                                                                             >> 0x1aU)) 
                                                                           << 0x1aU))) 
                                                                    | ((0x2000000U 
                                                                        & (((2U 
                                                                             == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                             ? 
                                                                            (vlSelfRef.alu_tb__DOT__src1_i 
                                                                             >> 6U)
                                                                             : 
                                                                            (vlSelfRef.alu_tb__DOT__src1_i 
                                                                             >> 0x19U)) 
                                                                           << 0x19U)) 
                                                                       | (0x1000000U 
                                                                          & (((2U 
                                                                               == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                               ? 
                                                                              (vlSelfRef.alu_tb__DOT__src1_i 
                                                                               >> 7U)
                                                                               : 
                                                                              (vlSelfRef.alu_tb__DOT__src1_i 
                                                                               >> 0x18U)) 
                                                                             << 0x18U))))) 
                                                                | ((((0x800000U 
                                                                      & (((2U 
                                                                           == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                           ? 
                                                                          (vlSelfRef.alu_tb__DOT__src1_i 
                                                                           >> 8U)
                                                                           : 
                                                                          (vlSelfRef.alu_tb__DOT__src1_i 
                                                                           >> 0x17U)) 
                                                                         << 0x17U)) 
                                                                     | (0x400000U 
                                                                        & (((2U 
                                                                             == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                             ? 
                                                                            (vlSelfRef.alu_tb__DOT__src1_i 
                                                                             >> 9U)
                                                                             : 
                                                                            (vlSelfRef.alu_tb__DOT__src1_i 
                                                                             >> 0x16U)) 
                                                                           << 0x16U))) 
                                                                    | ((0x200000U 
                                                                        & (((2U 
                                                                             == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                             ? 
                                                                            (vlSelfRef.alu_tb__DOT__src1_i 
                                                                             >> 0xaU)
                                                                             : 
                                                                            (vlSelfRef.alu_tb__DOT__src1_i 
                                                                             >> 0x15U)) 
                                                                           << 0x15U)) 
                                                                       | (0x100000U 
                                                                          & (((2U 
                                                                               == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                               ? 
                                                                              (vlSelfRef.alu_tb__DOT__src1_i 
                                                                               >> 0xbU)
                                                                               : 
                                                                              (vlSelfRef.alu_tb__DOT__src1_i 
                                                                               >> 0x14U)) 
                                                                             << 0x14U)))) 
                                                                   | (((0x80000U 
                                                                        & (((2U 
                                                                             == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                             ? 
                                                                            (vlSelfRef.alu_tb__DOT__src1_i 
                                                                             >> 0xcU)
                                                                             : 
                                                                            (vlSelfRef.alu_tb__DOT__src1_i 
                                                                             >> 0x13U)) 
                                                                           << 0x13U)) 
                                                                       | (0x40000U 
                                                                          & (((2U 
                                                                               == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                               ? 
                                                                              (vlSelfRef.alu_tb__DOT__src1_i 
                                                                               >> 0xdU)
                                                                               : 
                                                                              (vlSelfRef.alu_tb__DOT__src1_i 
                                                                               >> 0x12U)) 
                                                                             << 0x12U))) 
                                                                      | ((0x20000U 
                                                                          & (((2U 
                                                                               == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                               ? 
                                                                              (vlSelfRef.alu_tb__DOT__src1_i 
                                                                               >> 0xeU)
                                                                               : 
                                                                              (vlSelfRef.alu_tb__DOT__src1_i 
                                                                               >> 0x11U)) 
                                                                             << 0x11U)) 
                                                                         | (0x10000U 
                                                                            & (((2U 
                                                                                == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                                 ? 
                                                                                (vlSelfRef.alu_tb__DOT__src1_i 
                                                                                >> 0xfU)
                                                                                 : 
                                                                                (vlSelfRef.alu_tb__DOT__src1_i 
                                                                                >> 0x10U)) 
                                                                               << 0x10U)))))) 
                                                               | (((((0x8000U 
                                                                      & (((2U 
                                                                           == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                           ? 
                                                                          (vlSelfRef.alu_tb__DOT__src1_i 
                                                                           >> 0x10U)
                                                                           : 
                                                                          (vlSelfRef.alu_tb__DOT__src1_i 
                                                                           >> 0xfU)) 
                                                                         << 0xfU)) 
                                                                     | (0x4000U 
                                                                        & (((2U 
                                                                             == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                             ? 
                                                                            (vlSelfRef.alu_tb__DOT__src1_i 
                                                                             >> 0x11U)
                                                                             : 
                                                                            (vlSelfRef.alu_tb__DOT__src1_i 
                                                                             >> 0xeU)) 
                                                                           << 0xeU))) 
                                                                    | ((0x2000U 
                                                                        & (((2U 
                                                                             == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                             ? 
                                                                            (vlSelfRef.alu_tb__DOT__src1_i 
                                                                             >> 0x12U)
                                                                             : 
                                                                            (vlSelfRef.alu_tb__DOT__src1_i 
                                                                             >> 0xdU)) 
                                                                           << 0xdU)) 
                                                                       | (0x1000U 
                                                                          & (((2U 
                                                                               == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                               ? 
                                                                              (vlSelfRef.alu_tb__DOT__src1_i 
                                                                               >> 0x13U)
                                                                               : 
                                                                              (vlSelfRef.alu_tb__DOT__src1_i 
                                                                               >> 0xcU)) 
                                                                             << 0xcU)))) 
                                                                   | (((0x800U 
                                                                        & (((2U 
                                                                             == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                             ? 
                                                                            (vlSelfRef.alu_tb__DOT__src1_i 
                                                                             >> 0x14U)
                                                                             : 
                                                                            (vlSelfRef.alu_tb__DOT__src1_i 
                                                                             >> 0xbU)) 
                                                                           << 0xbU)) 
                                                                       | (0x400U 
                                                                          & (((2U 
                                                                               == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                               ? 
                                                                              (vlSelfRef.alu_tb__DOT__src1_i 
                                                                               >> 0x15U)
                                                                               : 
                                                                              (vlSelfRef.alu_tb__DOT__src1_i 
                                                                               >> 0xaU)) 
                                                                             << 0xaU))) 
                                                                      | ((0x200U 
                                                                          & (((2U 
                                                                               == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                               ? 
                                                                              (vlSelfRef.alu_tb__DOT__src1_i 
                                                                               >> 0x16U)
                                                                               : 
                                                                              (vlSelfRef.alu_tb__DOT__src1_i 
                                                                               >> 9U)) 
                                                                             << 9U)) 
                                                                         | (0x100U 
                                                                            & (((2U 
                                                                                == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                                 ? 
                                                                                (vlSelfRef.alu_tb__DOT__src1_i 
                                                                                >> 0x17U)
                                                                                 : 
                                                                                (vlSelfRef.alu_tb__DOT__src1_i 
                                                                                >> 8U)) 
                                                                               << 8U))))) 
                                                                  | ((((0x80U 
                                                                        & (((2U 
                                                                             == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                             ? 
                                                                            (vlSelfRef.alu_tb__DOT__src1_i 
                                                                             >> 0x18U)
                                                                             : 
                                                                            (vlSelfRef.alu_tb__DOT__src1_i 
                                                                             >> 7U)) 
                                                                           << 7U)) 
                                                                       | (0x40U 
                                                                          & (((2U 
                                                                               == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                               ? 
                                                                              (vlSelfRef.alu_tb__DOT__src1_i 
                                                                               >> 0x19U)
                                                                               : 
                                                                              (vlSelfRef.alu_tb__DOT__src1_i 
                                                                               >> 6U)) 
                                                                             << 6U))) 
                                                                      | ((0x20U 
                                                                          & (((2U 
                                                                               == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                               ? 
                                                                              (vlSelfRef.alu_tb__DOT__src1_i 
                                                                               >> 0x1aU)
                                                                               : 
                                                                              (vlSelfRef.alu_tb__DOT__src1_i 
                                                                               >> 5U)) 
                                                                             << 5U)) 
                                                                         | (0x10U 
                                                                            & (((2U 
                                                                                == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                                 ? 
                                                                                (vlSelfRef.alu_tb__DOT__src1_i 
                                                                                >> 0x1bU)
                                                                                 : 
                                                                                (vlSelfRef.alu_tb__DOT__src1_i 
                                                                                >> 4U)) 
                                                                               << 4U)))) 
                                                                     | (((8U 
                                                                          & (((2U 
                                                                               == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                               ? 
                                                                              (vlSelfRef.alu_tb__DOT__src1_i 
                                                                               >> 0x1cU)
                                                                               : 
                                                                              (vlSelfRef.alu_tb__DOT__src1_i 
                                                                               >> 3U)) 
                                                                             << 3U)) 
                                                                         | (4U 
                                                                            & (((2U 
                                                                                == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                                 ? 
                                                                                (vlSelfRef.alu_tb__DOT__src1_i 
                                                                                >> 0x1dU)
                                                                                 : 
                                                                                (vlSelfRef.alu_tb__DOT__src1_i 
                                                                                >> 2U)) 
                                                                               << 2U))) 
                                                                        | ((2U 
                                                                            & (((2U 
                                                                                == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                                 ? 
                                                                                (vlSelfRef.alu_tb__DOT__src1_i 
                                                                                >> 0x1eU)
                                                                                 : 
                                                                                (vlSelfRef.alu_tb__DOT__src1_i 
                                                                                >> 1U)) 
                                                                               << 1U)) 
                                                                           | (1U 
                                                                              & ((2U 
                                                                                == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                                                 ? 
                                                                                (vlSelfRef.alu_tb__DOT__src1_i 
                                                                                >> 0x1fU)
                                                                                 : vlSelfRef.alu_tb__DOT__src1_i)))))))))), 
                                           (0x1fU & vlSelfRef.alu_tb__DOT__src2_i)));
    alu_tb__DOT__dut__DOT__is_sub = ((1U == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i)) 
                                     | ((3U == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i)) 
                                        | (4U == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))));
    alu_tb__DOT__dut__DOT__shift_res = ((((((((2U == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                               ? (IData)(alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31)
                                               : (IData)(
                                                         (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                          >> 0x1fU))) 
                                             << 0x1fU) 
                                            | (0x40000000U 
                                               & (((2U 
                                                    == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                    ? (IData)(
                                                              (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                               >> 1U))
                                                    : (IData)(
                                                              (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                               >> 0x1eU))) 
                                                  << 0x1eU))) 
                                           | ((0x20000000U 
                                               & (((2U 
                                                    == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                    ? (IData)(
                                                              (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                               >> 2U))
                                                    : (IData)(
                                                              (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                               >> 0x1dU))) 
                                                  << 0x1dU)) 
                                              | (0x10000000U 
                                                 & (((2U 
                                                      == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                      ? (IData)(
                                                                (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                 >> 3U))
                                                      : (IData)(
                                                                (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                 >> 0x1cU))) 
                                                    << 0x1cU)))) 
                                          | (((0x8000000U 
                                               & (((2U 
                                                    == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                    ? (IData)(
                                                              (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                               >> 4U))
                                                    : (IData)(
                                                              (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                               >> 0x1bU))) 
                                                  << 0x1bU)) 
                                              | (0x4000000U 
                                                 & (((2U 
                                                      == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                      ? (IData)(
                                                                (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                 >> 5U))
                                                      : (IData)(
                                                                (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                 >> 0x1aU))) 
                                                    << 0x1aU))) 
                                             | ((0x2000000U 
                                                 & (((2U 
                                                      == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                      ? (IData)(
                                                                (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                 >> 6U))
                                                      : (IData)(
                                                                (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                 >> 0x19U))) 
                                                    << 0x19U)) 
                                                | (0x1000000U 
                                                   & (((2U 
                                                        == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                        ? (IData)(
                                                                  (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                   >> 7U))
                                                        : (IData)(
                                                                  (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                   >> 0x18U))) 
                                                      << 0x18U))))) 
                                         | ((((0x800000U 
                                               & (((2U 
                                                    == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                    ? (IData)(
                                                              (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                               >> 8U))
                                                    : (IData)(
                                                              (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                               >> 0x17U))) 
                                                  << 0x17U)) 
                                              | (0x400000U 
                                                 & (((2U 
                                                      == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                      ? (IData)(
                                                                (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                 >> 9U))
                                                      : (IData)(
                                                                (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                 >> 0x16U))) 
                                                    << 0x16U))) 
                                             | ((0x200000U 
                                                 & (((2U 
                                                      == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                      ? (IData)(
                                                                (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                 >> 0xaU))
                                                      : (IData)(
                                                                (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                 >> 0x15U))) 
                                                    << 0x15U)) 
                                                | (0x100000U 
                                                   & (((2U 
                                                        == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                        ? (IData)(
                                                                  (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                   >> 0xbU))
                                                        : (IData)(
                                                                  (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                   >> 0x14U))) 
                                                      << 0x14U)))) 
                                            | (((0x80000U 
                                                 & (((2U 
                                                      == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                      ? (IData)(
                                                                (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                 >> 0xcU))
                                                      : (IData)(
                                                                (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                 >> 0x13U))) 
                                                    << 0x13U)) 
                                                | (0x40000U 
                                                   & (((2U 
                                                        == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                        ? (IData)(
                                                                  (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                   >> 0xdU))
                                                        : (IData)(
                                                                  (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                   >> 0x12U))) 
                                                      << 0x12U))) 
                                               | ((0x20000U 
                                                   & (((2U 
                                                        == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                        ? (IData)(
                                                                  (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                   >> 0xeU))
                                                        : (IData)(
                                                                  (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                   >> 0x11U))) 
                                                      << 0x11U)) 
                                                  | (0x10000U 
                                                     & (((2U 
                                                          == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                          ? (IData)(
                                                                    (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                     >> 0xfU))
                                                          : (IData)(
                                                                    (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                     >> 0x10U))) 
                                                        << 0x10U)))))) 
                                        | (((((0x8000U 
                                               & (((2U 
                                                    == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                    ? (IData)(
                                                              (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                               >> 0x10U))
                                                    : (IData)(
                                                              (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                               >> 0xfU))) 
                                                  << 0xfU)) 
                                              | (0x4000U 
                                                 & (((2U 
                                                      == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                      ? (IData)(
                                                                (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                 >> 0x11U))
                                                      : (IData)(
                                                                (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                 >> 0xeU))) 
                                                    << 0xeU))) 
                                             | ((0x2000U 
                                                 & (((2U 
                                                      == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                      ? (IData)(
                                                                (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                 >> 0x12U))
                                                      : (IData)(
                                                                (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                 >> 0xdU))) 
                                                    << 0xdU)) 
                                                | (0x1000U 
                                                   & (((2U 
                                                        == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                        ? (IData)(
                                                                  (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                   >> 0x13U))
                                                        : (IData)(
                                                                  (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                   >> 0xcU))) 
                                                      << 0xcU)))) 
                                            | (((0x800U 
                                                 & (((2U 
                                                      == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                      ? (IData)(
                                                                (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                 >> 0x14U))
                                                      : (IData)(
                                                                (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                 >> 0xbU))) 
                                                    << 0xbU)) 
                                                | (0x400U 
                                                   & (((2U 
                                                        == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                        ? (IData)(
                                                                  (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                   >> 0x15U))
                                                        : (IData)(
                                                                  (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                   >> 0xaU))) 
                                                      << 0xaU))) 
                                               | ((0x200U 
                                                   & (((2U 
                                                        == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                        ? (IData)(
                                                                  (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                   >> 0x16U))
                                                        : (IData)(
                                                                  (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                   >> 9U))) 
                                                      << 9U)) 
                                                  | (0x100U 
                                                     & (((2U 
                                                          == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                          ? (IData)(
                                                                    (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                     >> 0x17U))
                                                          : (IData)(
                                                                    (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                     >> 8U))) 
                                                        << 8U))))) 
                                           | ((((0x80U 
                                                 & (((2U 
                                                      == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                      ? (IData)(
                                                                (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                 >> 0x18U))
                                                      : (IData)(
                                                                (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                 >> 7U))) 
                                                    << 7U)) 
                                                | (0x40U 
                                                   & (((2U 
                                                        == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                        ? (IData)(
                                                                  (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                   >> 0x19U))
                                                        : (IData)(
                                                                  (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                   >> 6U))) 
                                                      << 6U))) 
                                               | ((0x20U 
                                                   & (((2U 
                                                        == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                        ? (IData)(
                                                                  (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                   >> 0x1aU))
                                                        : (IData)(
                                                                  (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                   >> 5U))) 
                                                      << 5U)) 
                                                  | (0x10U 
                                                     & (((2U 
                                                          == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                          ? (IData)(
                                                                    (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                     >> 0x1bU))
                                                          : (IData)(
                                                                    (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                     >> 4U))) 
                                                        << 4U)))) 
                                              | (((8U 
                                                   & (((2U 
                                                        == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                        ? (IData)(
                                                                  (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                   >> 0x1cU))
                                                        : (IData)(
                                                                  (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                   >> 3U))) 
                                                      << 3U)) 
                                                  | (4U 
                                                     & (((2U 
                                                          == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                          ? (IData)(
                                                                    (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                     >> 0x1dU))
                                                          : (IData)(
                                                                    (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                     >> 2U))) 
                                                        << 2U))) 
                                                 | ((2U 
                                                     & (((2U 
                                                          == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                          ? (IData)(
                                                                    (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                     >> 0x1eU))
                                                          : (IData)(
                                                                    (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                     >> 1U))) 
                                                        << 1U)) 
                                                    | (1U 
                                                       & ((2U 
                                                           == (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                           ? (IData)(
                                                                     (alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31 
                                                                      >> 0x1fU))
                                                           : (IData)(alu_tb__DOT__dut__DOT____VdfgRegularize_h5f12ffbc_0_31))))))));
    alu_tb__DOT__dut__DOT__operand_b = ((IData)(alu_tb__DOT__dut__DOT__is_sub)
                                         ? (~ vlSelfRef.alu_tb__DOT__src2_i)
                                         : vlSelfRef.alu_tb__DOT__src2_i);
    alu_tb__DOT__dut__DOT__arith_res = (0x1ffffffffULL 
                                        & ((QData)((IData)(vlSelfRef.alu_tb__DOT__src1_i)) 
                                           + ((QData)((IData)(alu_tb__DOT__dut__DOT__operand_b)) 
                                              + (QData)((IData)(alu_tb__DOT__dut__DOT__is_sub)))));
    vlSelfRef.alu_tb__DOT__carry_o = 0U;
    alu_tb__DOT__dut__DOT__ovfl_flag = (((vlSelfRef.alu_tb__DOT__src1_i 
                                          >> 0x1fU) 
                                         == (alu_tb__DOT__dut__DOT__operand_b 
                                             >> 0x1fU)) 
                                        & ((1U & (IData)(
                                                         (alu_tb__DOT__dut__DOT__arith_res 
                                                          >> 0x1fU))) 
                                           != (vlSelfRef.alu_tb__DOT__src1_i 
                                               >> 0x1fU)));
    vlSelfRef.alu_tb__DOT__ovfl_o = 0U;
    if ((1U & (~ ((IData)(vlSelfRef.alu_tb__DOT__alu_op_i) 
                  >> 3U)))) {
        if ((1U & (~ ((IData)(vlSelfRef.alu_tb__DOT__alu_op_i) 
                      >> 2U)))) {
            if ((1U & (~ ((IData)(vlSelfRef.alu_tb__DOT__alu_op_i) 
                          >> 1U)))) {
                vlSelfRef.alu_tb__DOT__carry_o = (1U 
                                                  & (IData)(
                                                            (alu_tb__DOT__dut__DOT__arith_res 
                                                             >> 0x20U)));
                vlSelfRef.alu_tb__DOT__ovfl_o = alu_tb__DOT__dut__DOT__ovfl_flag;
            }
        }
    }
    vlSelfRef.alu_tb__DOT__res_o = ((8U & (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                     ? ((4U & (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                         ? vlSelfRef.alu_tb__DOT__src2_i
                                         : ((2U & (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                             ? vlSelfRef.alu_tb__DOT__src2_i
                                             : ((1U 
                                                 & (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                 ? 
                                                (vlSelfRef.alu_tb__DOT__src1_i 
                                                 & vlSelfRef.alu_tb__DOT__src2_i)
                                                 : 
                                                (vlSelfRef.alu_tb__DOT__src1_i 
                                                 | vlSelfRef.alu_tb__DOT__src2_i))))
                                     : ((4U & (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                         ? ((2U & (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                             ? alu_tb__DOT__dut__DOT__shift_res
                                             : ((1U 
                                                 & (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                 ? 
                                                (vlSelfRef.alu_tb__DOT__src1_i 
                                                 ^ vlSelfRef.alu_tb__DOT__src2_i)
                                                 : 
                                                (1U 
                                                 & (~ (IData)(
                                                              (alu_tb__DOT__dut__DOT__arith_res 
                                                               >> 0x20U))))))
                                         : ((2U & (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                             ? ((1U 
                                                 & (IData)(vlSelfRef.alu_tb__DOT__alu_op_i))
                                                 ? 
                                                (1U 
                                                 & ((IData)(
                                                            (alu_tb__DOT__dut__DOT__arith_res 
                                                             >> 0x1fU)) 
                                                    ^ (IData)(alu_tb__DOT__dut__DOT__ovfl_flag)))
                                                 : alu_tb__DOT__dut__DOT__shift_res)
                                             : (IData)(alu_tb__DOT__dut__DOT__arith_res))));
    vlSelfRef.alu_tb__DOT__z_o = ((IData)(alu_tb__DOT__dut__DOT__is_sub)
                                   ? (vlSelfRef.alu_tb__DOT__src1_i 
                                      == vlSelfRef.alu_tb__DOT__src2_i)
                                   : (0U == vlSelfRef.alu_tb__DOT__res_o));
}

void Valu_tb___024root___eval_nba(Valu_tb___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Valu_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Valu_tb___024root___eval_nba\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VnbaTriggered.word(0U))) {
        Valu_tb___024root___act_sequent__TOP__0(vlSelf);
    }
}

void Valu_tb___024root___timing_resume(Valu_tb___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Valu_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Valu_tb___024root___timing_resume\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VactTriggered.word(0U))) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Valu_tb___024root___eval_triggers__act(Valu_tb___024root* vlSelf);

bool Valu_tb___024root___eval_phase__act(Valu_tb___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Valu_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Valu_tb___024root___eval_phase__act\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Init
    VlTriggerVec<1> __VpreTriggered;
    CData/*0:0*/ __VactExecute;
    // Body
    Valu_tb___024root___eval_triggers__act(vlSelf);
    __VactExecute = vlSelfRef.__VactTriggered.any();
    if (__VactExecute) {
        __VpreTriggered.andNot(vlSelfRef.__VactTriggered, vlSelfRef.__VnbaTriggered);
        vlSelfRef.__VnbaTriggered.thisOr(vlSelfRef.__VactTriggered);
        Valu_tb___024root___timing_resume(vlSelf);
        Valu_tb___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

bool Valu_tb___024root___eval_phase__nba(Valu_tb___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Valu_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Valu_tb___024root___eval_phase__nba\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Init
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = vlSelfRef.__VnbaTriggered.any();
    if (__VnbaExecute) {
        Valu_tb___024root___eval_nba(vlSelf);
        vlSelfRef.__VnbaTriggered.clear();
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Valu_tb___024root___dump_triggers__nba(Valu_tb___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Valu_tb___024root___dump_triggers__act(Valu_tb___024root* vlSelf);
#endif  // VL_DEBUG

void Valu_tb___024root___eval(Valu_tb___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Valu_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Valu_tb___024root___eval\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Init
    IData/*31:0*/ __VnbaIterCount;
    CData/*0:0*/ __VnbaContinue;
    // Body
    __VnbaIterCount = 0U;
    __VnbaContinue = 1U;
    while (__VnbaContinue) {
        if (VL_UNLIKELY((0x64U < __VnbaIterCount))) {
#ifdef VL_DEBUG
            Valu_tb___024root___dump_triggers__nba(vlSelf);
#endif
            VL_FATAL_MT("tests/alu_tb.sv", 4, "", "NBA region did not converge.");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        __VnbaContinue = 0U;
        vlSelfRef.__VactIterCount = 0U;
        vlSelfRef.__VactContinue = 1U;
        while (vlSelfRef.__VactContinue) {
            if (VL_UNLIKELY((0x64U < vlSelfRef.__VactIterCount))) {
#ifdef VL_DEBUG
                Valu_tb___024root___dump_triggers__act(vlSelf);
#endif
                VL_FATAL_MT("tests/alu_tb.sv", 4, "", "Active region did not converge.");
            }
            vlSelfRef.__VactIterCount = ((IData)(1U) 
                                         + vlSelfRef.__VactIterCount);
            vlSelfRef.__VactContinue = 0U;
            if (Valu_tb___024root___eval_phase__act(vlSelf)) {
                vlSelfRef.__VactContinue = 1U;
            }
        }
        if (Valu_tb___024root___eval_phase__nba(vlSelf)) {
            __VnbaContinue = 1U;
        }
    }
}

#ifdef VL_DEBUG
void Valu_tb___024root___eval_debug_assertions(Valu_tb___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Valu_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Valu_tb___024root___eval_debug_assertions\n"); );
    auto& vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
