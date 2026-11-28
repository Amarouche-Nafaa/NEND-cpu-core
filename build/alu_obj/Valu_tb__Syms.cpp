// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table implementation internals

#include "Valu_tb__pch.h"
#include "Valu_tb.h"
#include "Valu_tb___024root.h"
#include "Valu_tb___024unit.h"

// FUNCTIONS
Valu_tb__Syms::~Valu_tb__Syms()
{
}

Valu_tb__Syms::Valu_tb__Syms(VerilatedContext* contextp, const char* namep, Valu_tb* modelp)
    : VerilatedSyms{contextp}
    // Setup internal state of the Syms class
    , __Vm_modelp{modelp}
    // Setup module instances
    , TOP{this, namep}
{
        // Check resources
        Verilated::stackCheck(462);
    // Configure time unit / time precision
    _vm_contextp__->timeunit(-9);
    _vm_contextp__->timeprecision(-12);
    // Setup each module's pointers to their submodules
    // Setup each module's pointer back to symbol table (for public functions)
    TOP.__Vconfigure(true);
    // Setup scopes
    __Vscope_alu_tb.configure(this, name(), "alu_tb", "alu_tb", "<null>", -9, VerilatedScope::SCOPE_OTHER);
    __Vscope_alu_tb__unnamedblk1.configure(this, name(), "alu_tb.unnamedblk1", "unnamedblk1", "<null>", -9, VerilatedScope::SCOPE_OTHER);
}
