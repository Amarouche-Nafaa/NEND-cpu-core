# Run the NEND Zybo SoC testbench using Vivado's built-in XSim simulator.
# Usage: vivado -mode batch -source vivado/sim_zybo_app.tcl -tclargs life

set valid_apps {life weighted_min pid_controller}
set app [expr {$argc ? [lindex $argv 0] : "life"}]
if {[lsearch -exact $valid_apps $app] < 0} {
    error "Unknown APP '$app'. Choose one of: $valid_apps"
}

set script_dir [file dirname [file normalize [info script]]]
set root [file normalize [file join $script_dir ..]]
set firmware [file normalize [file join $root build zybo "${app}.hex"]]
set testbench [file normalize [file join $root tests nend_zybo_soc_tb.sv]]
if {![file exists $firmware]} {
    error "Missing $firmware. Build or restore the supplied HEX image first."
}
if {![file exists $testbench]} {
    error "Missing simulation testbench: $testbench"
}

set mode [lsearch -exact $valid_apps $app]
set fw_generic [string map {\\ /} $firmware]

# Reuse the same part, RTL list, constraints, and firmware setup as the board project.
source [file join $root vivado create_zybo_project.tcl]

add_files -fileset sim_1 -norecurse $testbench
set_property top nend_zybo_soc_tb [get_filesets sim_1]
set_property top_lib xil_defaultlib [get_filesets sim_1]
set_property generic [list \
    "EXPECT_MODE=$mode" \
    [format {FIRMWARE_PATH="%s"} $fw_generic] \
] [get_filesets sim_1]
update_compile_order -fileset sim_1
set_property xsim.simulate.runtime all [get_filesets sim_1]

puts "Running XSim testbench for APP=$app with firmware $firmware"
launch_simulation -simset sim_1 -mode behavioral
run all
close_sim
close_project
