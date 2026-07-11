<<<<<<< HEAD
# BigInt
=======
# BigInt Implementation in C++

An arbitrary-precision integer library (`BigInt`) written in C++ that handles arithmetic with numbers larger than standard primitive data types (`long long`). This library optimizes spatial memory by packing numeric sequences into block structures and accelerates massive multiplication sets through the **Karatsuba Algorithm**.

---

## Features

*   **Arbitrary Precision:** Handle digits scaling past normal hardware restrictions.
*   **Base-10^9 Optimization:** Speeds up operations by storing 9 digits per vector block element rather than single-digit blocks.
*   **Sign Handling:** Robust arithmetic across explicit combinations of positive, negative, and zero valuations.
*   **Asymptotic Optimization:** 
    *   **Addition / Subtraction:** $O(N)$ linear processing.
    *   **Multiplication:** Dynamic fall-back strategy applying Grade-School Multiplication $O(N^2)$ for small targets and Karatsuba Multiplication $O(N^{\log_2 3}) \approx O(N^{1.58})$ for huge strings.

---

## Technical Architecture

The architecture models base conversions mathematically using standard base tracking layout formats:

$$BASE = 10^{BLOCKSIZE} = 10^9$$

Digits are read inversely to organize data layout patterns inside sequential vector structures, preserving unit progression alignments natively during vector iteration blocks.

---

## Compiling and Running

You can compile the project using any modern C++ compiler (C++17 or later recommended).

### Manual Compilation
```bash
g++ -std=c++17 main.cpp BigInt.cpp -o bigint_tests
>>>>>>> edade9a (BigInt implementation)
