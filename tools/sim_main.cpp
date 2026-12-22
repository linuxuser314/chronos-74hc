#include <cstdint>
#include <memory>
#include <verilated.h>
#include <verilated_vcd_c.h>

#define STR(x) #x
#define XSTR(x) STR(x)

#include XSTR(MOD_HEADER)

struct SimContext {
    MOD_TYPE* dut;
    VerilatedVcdC* tfp;
    uint64_t time = 0;

    void eval_dump() {
        dut->eval();
        tfp->dump(time++);
    }

    // Standard rising-edge tick for a signal named clk
    // (Adjust clk name or pass a reference if your top modules differ)
    template <typename ClkT>
    void tick(ClkT& clk) {
        clk = 0;
        eval_dump();
        clk = 1;
        eval_dump();
    }
};

#include XSTR(TEST_HEADER)

int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);
    Verilated::traceEverOn(true);

    auto dut = std::make_unique<MOD_TYPE>();
    auto tfp = std::make_unique<VerilatedVcdC>();

    dut->trace(tfp.get(), 99);
    tfp->open(XSTR(FST_NAME));

    SimContext sim{dut.get(), tfp.get(), 0};
    int rc = run_tests(sim, dut.get());

    tfp->close();
    dut->final();
    return rc;
}