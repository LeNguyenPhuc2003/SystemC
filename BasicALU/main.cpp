#include <systemc.h>
#include <iostream>
#include <iomanip>

enum ALUOpCode : uint32_t {
    ADD   = 0,
    SUB   = 1,
    AND   = 2,
    OR    = 3,
    XOR   = 4,
    NOT   = 5,
    SLL   = 6,
    SRL   = 7,
    SRA   = 8,
    SLT   = 9,
    SLTU  = 10,
    PASSB = 11
};

SC_MODULE(ALU) {
    sc_in<sc_uint<8>>  A, B;
    sc_in<sc_uint<4>>  opcode;   
    sc_out<sc_uint<8>> result;
    sc_out<bool>       zero_flag;

    void compute() {
        sc_uint<8> val_a = A.read();
        sc_uint<8> val_b = B.read();
        sc_uint<8> res;

        switch (opcode.read()) {
            case ADD:   res = val_a + val_b;                                                                    break;
            case SUB:   res = val_a - val_b;                                                                    break;
            case AND:   res = val_a & val_b;                                                                    break;
            case OR:    res = val_a | val_b;                                                                    break;
            case XOR:   res = val_a ^ val_b;                                                                    break;
            case NOT:   res = ~val_a;                                                                           break;
            case SLL:   res = val_a << val_b;                                                                   break;
            case SRL:   res = val_a >> val_b;                                                                   break;
            // SRA: shift right arithmetic - replicate sign bit on the left
            // If val_b is 0 or val_a is positive, it's just a logical shift : val_a >> val_b
            // Else, val_a is negative, build the mask to fill in the left bits with 1s: (0xFF << (8 - val_b))
            case SRA:   res = (val_a >> val_b) | (val_b > 0 ? (val_a & 0x80) ? (0xFF << (8 - val_b)) : 0 : 0);  break;
            case SLT:   res = (sc_int<8>(val_a) < sc_int<8>(val_b)) ? 1 : 0;                                    break;
            case SLTU:  res = (val_a < val_b) ? 1 : 0;                                                          break;
            case PASSB: res = val_b;                                                                            break;
            default:    res = 0;
        }

        result.write(res);
        zero_flag.write(res == 0);
    }

    SC_CTOR(ALU) {
        SC_METHOD(compute);
        sensitive << A << B << opcode;
    }
};

// ---------------------------------------------------------------------------
// Helper: drives inputs, waits one delta cycle, checks result
// ---------------------------------------------------------------------------
static int g_pass = 0;
static int g_fail = 0;

SC_MODULE(toplevel) {
    ALU alu;

    sc_signal<sc_uint<8>> in_a, in_b, out_result;
    sc_signal<sc_uint<4>> in_opcode;   // FIX: match corrected port width
    sc_signal<bool>       out_zero_flag;

    // Drive inputs, wait for combinational settle, then check
    void apply_and_check(const char* label,
        uint8_t a, uint8_t b, ALUOp op,
        uint8_t expected)
    {
        in_a.write(a);
        in_b.write(b);
        in_opcode.write(op);
        wait(10, SC_NS);   // let combinational logic settle

        uint8_t got = out_result.read();
        if (got == expected) {
            std::cout << "  [PASS] " << label
                      << "  got=0x" << std::hex << std::setw(2)
                      << std::setfill('0') << (int)got << std::dec << "\n";
            ++g_pass;
        } else {
            std::cout << "  [FAIL] " << label
                      << "  expected=0x" << std::hex << std::setw(2)
                      << std::setfill('0') << (int)expected
                      << "  got=0x"      << std::setw(2)
                      << std::setfill('0') << (int)got << std::dec << "\n";
            ++g_fail;
        }
    }

    void process() {
        // ----------------------------------------------------------------
        // ADD
        // ----------------------------------------------------------------
        std::cout << "\n=== ADD ===\n";
        apply_and_check("10 + 5 = 15",           10, 5,  ADD,  15);
        apply_and_check("0 + 0 = 0",               0, 0,  ADD,   0);
        apply_and_check("42 + 0 = 42 (identity)", 42, 0,  ADD,  42);
        apply_and_check("0xFF + 1 = 0 (overflow)", 0xFF, 1, ADD, 0);
        apply_and_check("0x7F + 1 = 0x80",        0x7F, 1, ADD, 0x80);

        // ----------------------------------------------------------------
        // SUB
        // ----------------------------------------------------------------
        std::cout << "\n=== SUB ===\n";
        apply_and_check("10 - 3 = 7",               10, 3,  SUB,   7);
        apply_and_check("42 - 42 = 0",              42, 42, SUB,   0);
        apply_and_check("100 - 0 = 100 (identity)", 100, 0, SUB, 100);
        apply_and_check("0 - 1 = 0xFF (underflow)",  0, 1,  SUB, 0xFF);
        apply_and_check("1 - 2 = 0xFF (underflow)",  1, 2,  SUB, 0xFF);

        // ----------------------------------------------------------------
        // AND
        // ----------------------------------------------------------------
        std::cout << "\n=== AND ===\n";
        apply_and_check("0x0F & 0xF0 = 0",        0x0F, 0xF0, AND, 0x00);
        apply_and_check("0xFF & 0x0F = 0x0F",      0xFF, 0x0F, AND, 0x0F);
        apply_and_check("0xAB & 0xFF = 0xAB (identity)", 0xAB, 0xFF, AND, 0xAB);
        apply_and_check("0xFF & 0 = 0 (annihilator)",    0xFF, 0,    AND, 0);
        apply_and_check("0xAB & 0xAB = 0xAB (idempotent)", 0xAB, 0xAB, AND, 0xAB);

        // ----------------------------------------------------------------
        // OR
        // ----------------------------------------------------------------
        std::cout << "\n=== OR ===\n";
        apply_and_check("0x0F | 0xF0 = 0xFF",            0x0F, 0xF0, OR, 0xFF);
        apply_and_check("0xAB | 0 = 0xAB (identity)",    0xAB,    0, OR, 0xAB);
        apply_and_check("0xAB | 0xFF = 0xFF (annihilator)", 0xAB, 0xFF, OR, 0xFF);
        apply_and_check("0 | 0 = 0",                        0, 0, OR, 0);

        // ----------------------------------------------------------------
        // XOR
        // ----------------------------------------------------------------
        std::cout << "\n=== XOR ===\n";
        apply_and_check("0x0F ^ 0xFF = 0xF0 (bitwise NOT)",  0x0F, 0xFF, XOR, 0xF0);
        apply_and_check("0xAB ^ 0 = 0xAB (identity)",        0xAB,    0, XOR, 0xAB);
        apply_and_check("0xAB ^ 0xAB = 0 (self-inverse)",    0xAB, 0xAB, XOR, 0);
        apply_and_check("0x0F ^ 0xF0 = 0xFF",                0x0F, 0xF0, XOR, 0xFF);

        // ----------------------------------------------------------------
        // NOT  (B is ignored)
        // ----------------------------------------------------------------
        std::cout << "\n=== NOT ===\n";
        apply_and_check("~0x00 = 0xFF",  0x00, 0, NOT, 0xFF);
        apply_and_check("~0xFF = 0x00",  0xFF, 0, NOT, 0x00);
        apply_and_check("~0xAA = 0x55",  0xAA, 0, NOT, 0x55);
        apply_and_check("~0x0F = 0xF0",  0x0F, 0, NOT, 0xF0);

        // ----------------------------------------------------------------
        // SLL (shift left logical)
        // ----------------------------------------------------------------
        std::cout << "\n=== SLL ===\n";
        apply_and_check("0x01 << 1 = 0x02",             0x01, 1, SLL, 0x02);
        apply_and_check("0x01 << 4 = 0x10",             0x01, 4, SLL, 0x10);
        apply_and_check("0x40 << 1 = 0x80",             0x40, 1, SLL, 0x80);
        apply_and_check("0x80 << 1 = 0x00 (MSB lost)",  0x80, 1, SLL, 0x00);
        apply_and_check("0xFF << 2 = 0xFC",             0xFF, 2, SLL, 0xFC);

        // ----------------------------------------------------------------
        // SRL (shift right logical)
        // ----------------------------------------------------------------
        std::cout << "\n=== SRL ===\n";
        apply_and_check("0x80 >> 1 = 0x40 (zero-fill)", 0x80, 1, SRL, 0x40);
        apply_and_check("0xFF >> 2 = 0x3F",             0xFF, 2, SRL, 0x3F);
        apply_and_check("0x01 >> 1 = 0x00 (LSB lost)",  0x01, 1, SRL, 0x00);
        apply_and_check("0x80 >> 4 = 0x08",             0x80, 4, SRL, 0x08);

        // ----------------------------------------------------------------
        // SRA (shift right arithmetic)
        // ----------------------------------------------------------------
        std::cout << "\n=== SRA ===\n";
        apply_and_check("0x80 >>a 1 = 0xC0 (sign extend)",        0x80, 1, SRA, 0xC0);
        apply_and_check("0x80 >>a 4 = 0xF8 (sign extend 4 bits)", 0x80, 4, SRA, 0xF8);
        apply_and_check("0xFF >>a 3 = 0xFF (-1 stays -1)",         0xFF, 3, SRA, 0xFF);
        apply_and_check("0x40 >>a 2 = 0x10 (positive, no extend)", 0x40, 2, SRA, 0x10);

        // ----------------------------------------------------------------
        // SLT  (signed less-than)
        // ----------------------------------------------------------------
        std::cout << "\n=== SLT ===\n";
        apply_and_check("5 <s 10 -> 1",                     5,  10, SLT, 1);
        apply_and_check("10 <s 5 -> 0",                    10,   5, SLT, 0);
        apply_and_check("42 <s 42 -> 0 (equal)",           42,  42, SLT, 0);
        apply_and_check("0xFF(-1) <s 1 -> 1",            0xFF,   1, SLT, 1);
        apply_and_check("0x80(INT_MIN) <s 0x7F(INT_MAX) -> 1", 0x80, 0x7F, SLT, 1);
        apply_and_check("0x7F(INT_MAX) <s 0x80(INT_MIN) -> 0", 0x7F, 0x80, SLT, 0);

        // ----------------------------------------------------------------
        // SLTU  (unsigned less-than)
        // ----------------------------------------------------------------
        std::cout << "\n=== SLTU ===\n";
        apply_and_check("5 <u 10 -> 1",                     5,  10, SLTU, 1);
        apply_and_check("10 <u 5 -> 0",                    10,   5, SLTU, 0);
        apply_and_check("0xAB <u 0xAB -> 0 (equal)",     0xAB, 0xAB, SLTU, 0);
        apply_and_check("0xFF <u 1 -> 0 (UINT_MAX > 1)",  0xFF,   1, SLTU, 0);
        apply_and_check("1 <u 0xFF -> 1",                    1, 0xFF, SLTU, 1);
        apply_and_check("0 <u 1 -> 1",                       0,   1, SLTU, 1);
        apply_and_check("0x80 <u 0x7F -> 0 (128 > 127)",  0x80, 0x7F, SLTU, 0);

        // ----------------------------------------------------------------
        // PASSB  (A ignored, B passed through)
        // ----------------------------------------------------------------
        std::cout << "\n=== PASSB ===\n";
        apply_and_check("PASSB: B=0x42",        0xFF, 0x42, PASSB, 0x42);
        apply_and_check("PASSB: B=0x00",        0xFF, 0x00, PASSB, 0x00);
        apply_and_check("PASSB: B=0xFF",        0x00, 0xFF, PASSB, 0xFF);
        apply_and_check("PASSB: A=0x00, B=0xAB", 0x00, 0xAB, PASSB, 0xAB);

        // ----------------------------------------------------------------
        // Summary
        // ----------------------------------------------------------------
        std::cout << "\n========================================\n";
        std::cout << "  Results: " << g_pass << " passed, "
                                   << g_fail << " failed\n";
        std::cout << "========================================\n";

        sc_stop();
    }

    SC_CTOR(toplevel) : alu("alu") {
        SC_THREAD(process);

        alu.A(in_a);
        alu.B(in_b);
        alu.opcode(in_opcode);
        alu.result(out_result);
        alu.zero_flag(out_zero_flag);
    }
};

int sc_main(int argc, char* argv[]) {
    toplevel top("top");
    sc_start();   // sc_stop() inside process() will end simulation
    return (g_fail > 0) ? 1 : 0;
}