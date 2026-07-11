#ifndef BIGINT_H

#define BIGINT_H

#include <string>
#include <vector>
#include <iostream>
#include <cmath>
#include <iomanip>

#define BLOCKSIZE 9
#define BASE (int)pow(10, BLOCKSIZE)

typedef enum
{
    POSITIVE = 1,
    NEGATIVE = -1,
    NONE = 0
} SIGN;

using namespace std;

void trimWhiteSpaces(string &);
bool isValidNumber(const string &);

class BigInt
{
private:
    // fields
    vector<int> blocks;
    SIGN sign;

    // methods
    inline int compareMagnitudes(const BigInt &num1, const BigInt &num2) const;
    vector<int> addMagnitudes(const vector<int> &num1, const vector<int> &num2) const;
    vector<int> subMagnitudes(const vector<int> &num1, const vector<int> &num2) const;
    vector<int> multiplyBaseCase(const vector<int> &num1, const vector<int> &num2) const;
    vector<int> Karatsuba(const vector<int> &num1, const vector<int> &num2) const;
    vector<int> shiftBlocks(const vector<int> &v, int shift) const;
    void trimZeros();

public:
    BigInt();
    BigInt(string s);
    BigInt(const BigInt &other);

    BigInt operator+(const BigInt &other) const;
    BigInt operator-(const BigInt &other) const;
    BigInt operator*(const BigInt &other) const;
    BigInt operator/(const BigInt &other) const;
    BigInt operator%(const BigInt &other) const;
    BigInt abs() const;
    friend ostream &operator<<(ostream &os, const BigInt &bigInt);
    friend istream &operator>>(istream &is, BigInt &bigInt);
    bool operator==(const BigInt &other) const;
    bool operator!=(const BigInt &other) const;
    bool operator<(const BigInt &other) const;
    bool operator<=(const BigInt &other) const;
    bool operator>(const BigInt &other) const;
    bool operator>=(const BigInt &other) const;
};

#endif