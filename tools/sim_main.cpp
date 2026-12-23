#include <cassert>
#include <cstdint>
#include <memory>
#include <random>
#include <verilated.h>
#include <verilated_fst_c.h>

#define STR(x) #x
#define XSTR(x) STR(x)

#include XSTR(MOD_HEADER)

struct SimContext {
    MOD_TYPE* dut;
    VerilatedFstC* tfp;
    uint64_t time = 0;
    std::mt19937_64 rng{42}; // The Answer to Life, The Universe, and Everything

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

    // End-exclusive integer random helper: [begin, end)
    int rand(int begin, int end) {
        assert(begin < end);
        std::uniform_int_distribution<int> dist(begin, end - 1);
        return dist(rng);
    }
};

#include XSTR(TEST_HEADER)

int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);
    Verilated::traceEverOn(true);

    auto dut = std::make_unique<MOD_TYPE>();
    auto tfp = std::make_unique<VerilatedFstC>();

    dut->trace(tfp.get(), 99);
    tfp->open(XSTR(FST_NAME));

    SimContext sim{dut.get(), tfp.get(), 0};
    int rc = run_tests(sim, dut.get());

    tfp->close();
    dut->final();
    return rc;
}