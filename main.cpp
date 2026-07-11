#include "BigInt.hpp"
#include <iostream>
#include <cassert>
#include <chrono>

using namespace std;

// Helper function to print test status
void printTestResult(const string& testName, bool condition) {
    if (condition) {
        cout << "[PASS] " << testName << "\n";
    } else {
        cout << "[FAIL] " << testName << "\n";
        assert(false);
    }
}

int main() {
    cout << "=============================\n";
    cout << "   RUNNING BIGINT TEST SUITE \n";
    cout << "=============================\n\n";

    // --- 1. Constructor & Sign Management Tests ---
    BigInt zero;
    BigInt zeroStr("0");
    BigInt posStr("123456789");
    BigInt negStr("-123456789");
    BigInt spacesStr("   -500   ");

    printTestResult("Default Constructor (Zero)", zero == zeroStr);
    printTestResult("Trimming whitespaces & sign", spacesStr == BigInt("-500"));

    // --- 2. Comparison Operators Tests ---
    BigInt a("1000");
    BigInt b("2000");
    BigInt c("-1000");
    BigInt d("1000");

    printTestResult("Operator == (Equal)", a == d);
    printTestResult("Operator != (Not Equal)", a != b);
    printTestResult("Operator < (Positive comparison)", a < b);
    printTestResult("Operator > (Positive comparison)", b > a);
    printTestResult("Operator < (Negative comparison)", c < a);
    printTestResult("Operator <= (Equal case)", a <= d);
    printTestResult("Operator >= (Equal case)", a >= d);

    // --- 3. Addition Tests ---
    printTestResult("Positive + Positive", BigInt("500") + BigInt("600") == BigInt("1100"));
    printTestResult("Positive + Negative (Result Pos)", BigInt("1000") + BigInt("-400") == BigInt("600"));
    printTestResult("Positive + Negative (Result Neg)", BigInt("400") + BigInt("-1000") == BigInt("-600"));
    printTestResult("Negative + Negative", BigInt("-300") + BigInt("-400") == BigInt("-700"));
    printTestResult("Addition Zero Identity", BigInt("500") + BigInt("0") == BigInt("500"));
    printTestResult("Addition Cancellation", BigInt("500") + BigInt("-500") == BigInt("0"));

    // --- 4. Subtraction Tests ---
    printTestResult("Positive - Positive (Result Pos)", BigInt("1000") - BigInt("400") == BigInt("600"));
    printTestResult("Positive - Positive (Result Neg)", BigInt("400") - BigInt("1000") == BigInt("-600"));
    printTestResult("Negative - Negative", BigInt("-400") - BigInt("-1000") == BigInt("600"));
    printTestResult("Positive - Negative", BigInt("500") - BigInt("-500") == BigInt("1000"));
    printTestResult("Subtraction Cancellation", BigInt("500") - BigInt("500") == BigInt("0"));

    // --- 5. Multiplication (Karatsuba & Base Case) Tests ---
    printTestResult("Multiply by Zero", BigInt("123456") * BigInt("0") == BigInt("0"));
    printTestResult("Pos * Pos", BigInt("12") * BigInt("12") == BigInt("144"));
    printTestResult("Pos * Neg", BigInt("12") * BigInt("-12") == BigInt("-144"));
    printTestResult("Neg * Neg", BigInt("-12") * BigInt("-12") == BigInt("144"));

    // --- 6. Large Data Performance & Karatsuba Execution ---
    cout << "\n--- Large Calculation & Benchmark ---\n";
    BigInt num1("87945612984658745187948456178456198451984561452184518745218541274512384561845184514584584556");
    BigInt num2("8456189456231845623184561278456198451984561452184518745218541274513845618451845145845845845");

    auto start_add = chrono::steady_clock::now();
    BigInt sumResult = num1 + num2;
    auto end_add = chrono::steady_clock::now();
    chrono::duration<float> elapsed_add = end_add - start_add;

    auto start_mul = chrono::steady_clock::now();
    BigInt mulResult = num1 * num2;
    auto end_mul = chrono::steady_clock::now();
    chrono::duration<float> elapsed_mul = end_mul - start_mul;

    cout << "Large Sum Result Size: " << sumResult << "\n";
    cout << "Addition Time: " << elapsed_add.count() << " seconds\n";
    cout << "Multiplication Time (Karatsuba): " << elapsed_mul.count() << " seconds\n";

    cout << "\n=============================\n";
    cout << "  ALL TEST CASES PASSED \n";
    cout << "=============================\n";

    return 0;
}