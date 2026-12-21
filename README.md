# chronos-74hc

A discrete logic alarm clock built with **74HC series logic ICs**.

This is my first discrete logic project, my first PCB, and my first real electrical engineering project—a lot of firsts! :)

## Current Status & Workflow

Right now, I've taken **KiCad** for a spin to get comfortable with the tool. Rather than jumping straight into schematics, my plan is to model and verify the entire clock architecture in **SystemVerilog** using discrete 74HC logic libraries first, then move to PCB layout once the logic is verified.

- [x] Initial KiCad exploration
- [ ] Simulate & verify clock/alarm logic with Verilator
- [ ] Capture full schematic in KiCad
- [ ] PCB layout, fabrication, and assembly

## Tools & Simulation

- **HDL:** SystemVerilog (74HC discrete logic models)
- **Simulator:** [Verilator](https://www.veripool.org/verilator/) (via [OSS CAD Suite](https://github.com/YosysHQ/oss-cad-suite-build))
- **EDA / PCB:** [KiCad](https://www.kicad.org/)

### Running Simulations

*(Instructions coming soon once the first testbench is committed!)*