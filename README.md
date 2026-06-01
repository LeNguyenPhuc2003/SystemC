# SystemC Learning Projects

This repository contains two beginner-to-intermediate SystemC projects designed to demonstrate fundamental concepts of hardware modeling, simulation, and testbench development.

## Projects

### 1. Simple Adder

A basic combinational adder implemented in SystemC.

#### Features

* Two integer inputs (`a`, `b`)
* One integer output (`c`)
* Combinational logic implemented using `SC_METHOD`
* Simple testbench demonstrating signal assignment and simulation timing

#### Expected Output Format

10 ns : 0
20 ns : 3

---

### 2. 8-bit Arithmetic Logic Unit (ALU)

A more advanced combinational ALU supporting arithmetic, logical, comparison, and shift operations.

#### Features

* 8-bit operands (`A`, `B`)
* 4-bit opcode input
* 8-bit result output
* Zero flag output
* Comprehensive automated testbench

#### Supported Operations

| Opcode | Operation              | Description               |
| ------ | ---------------------- | ------------------------- |
| ADD    | Addition               | A + B                     |
| SUB    | Subtraction            | A - B                     |
| AND    | Bitwise AND            | A & B                     |
| OR     | Bitwise OR             | A | B                     |
| XOR    | Bitwise XOR            | A ^ B                     |
| NOT    | Bitwise NOT            | ~A                        |
| SLL    | Shift Left Logical     | A << B                    |
| SRL    | Shift Right Logical    | A >> B                    |
| SRA    | Shift Right Arithmetic | Sign-extended right shift |
| SLT    | Signed Less Than       | A < B (signed)            |
| SLTU   | Unsigned Less Than     | A < B (unsigned)          |
| PASSB  | Pass Through B         | Result = B                |

#### Test Coverage

The testbench validates:

* Normal arithmetic operations
* Overflow and underflow behavior
* Logical operations
* Shift operations
* Signed and unsigned comparisons
* Identity properties
* Edge cases
* Zero flag generation

Example test cases:

10 + 5 = 15
0xFF + 1 = 0 (overflow)
0x80 >>a 1 = 0xC0
0xFF(-1) <s 1 -> 1
PASSB: B=0x42

At the end of simulation a summary is generated:

========================================
  Results: XX passed, 0 failed
========================================


### Requirements

* C++17 compatible compiler
* SystemC library installed

## Learning Objectives

These projects were created to practice and demonstrate:

### SystemC Fundamentals

* Module creation (`SC_MODULE`)
* Ports and signals
* Event-driven simulation
* Sensitivity lists
* Threads vs methods
* Simulation timing

### Digital Design Concepts

* Combinational logic
* Arithmetic circuits
* ALU architecture
* Signed vs unsigned arithmetic
* Bitwise operations
* Shift operations
* Hardware verification

### Automated Verification Techniques

* Testbench development
* Automated checking
* Pass/fail reporting
* Edge case testing
* Regression testing

---

## Future Improvements

Potential extensions for the ALU include:

* Carry flag
* Overflow flag
* Negative flag
* Parameterized data width
* Multiplication and division operations
* Pipelined implementation
* Clocked (sequential) version
* Randomized test generation

---

## Author

Created as part of learning and practicing SystemC hardware modeling and digital design verification.
