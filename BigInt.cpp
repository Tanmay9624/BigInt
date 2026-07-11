#include "BigInt.hpp"
#include <assert.h>
// Constructors

BigInt::BigInt()
{
    blocks.push_back(0);
    sign = NONE;
}

BigInt::BigInt(const BigInt &other)
{
    this->sign = other.sign;
    for (auto block : other.blocks)
    {
        (this->blocks).push_back(block);
    }
}

BigInt::BigInt(string s)
{
    trimWhiteSpaces(s);
    sign = NONE;
    blocks.push_back(0);
    if (isValidNumber(s))
    {
        blocks.clear();
        sign = (s[0] == '-') ? NEGATIVE : POSITIVE;
        int signOffset = (s[0] == '-' || s[0] == '+') ? 1 : 0;
        int end = s.length();

        while (end > signOffset)
        {
            int start = max((int)(end - BLOCKSIZE), signOffset);
            blocks.push_back(stoi(s.substr(start, end - start)));
            end = start;
        }
        (*this).trimZeros();
    }
}

// Helpers
bool isValidNumber(const string &s)
{
    if (s.empty())
        return false;

    int start = (s[0] == '-' || s[0] == '+') ? 1 : 0;

    if (start == (int)s.length())
        return false;

    for (int i = start; i < (int)s.length(); i++)
    {
        if (s[i] < '0' || s[i] > '9')
            return false;
    }
    return true;
}

void trimWhiteSpaces(string &s)
{
    const string whitespace = " \t\n\f\v";

    size_t start = s.find_first_not_of(whitespace);
    if (start == string::npos)
    {
        s = "";
        return;
    }

    size_t end = s.find_last_not_of(whitespace);
    s = s.substr(start, end - start + 1);
}

inline int BigInt::compareMagnitudes(const BigInt &num1, const BigInt &num2) const
{
    if (num1.blocks.size() > num2.blocks.size())
        return 1;

    else if (num1.blocks.size() < num2.blocks.size())
        return -1;

    else
    {
        int size = num1.blocks.size();
        for (int i = size - 1; i >= 0; i--)
        {
            if (num1.blocks[i] > num2.blocks[i])
                return 1;

            else if (num1.blocks[i] < num2.blocks[i])
                return -1;
        }
    }

    return 0;
}
// Assumes num1.size() >= num2.size() — caller must guarantee this
vector<int> BigInt::addMagnitudes(const vector<int> &num1, const vector<int> &num2) const
{
    vector<int> result;
    int carry = 0;
    int n = max(num1.size(), num2.size());

    for (int i = 0; i < n || carry; i++)
    {
        int sum = carry;
        if (i < (int)num1.size())
            sum += num1[i];
        if (i < (int)num2.size())
            sum += num2[i];
        result.push_back(sum % BASE);
        carry = sum / BASE;
    }
    return result;
}

// Assumes |num1| >= |num2| — caller must guarantee this
vector<int> BigInt::subMagnitudes(const vector<int> &num1, const vector<int> &num2) const
{
    vector<int> result;
    int borrow = 0;

    for (int i = 0; i < (int)num1.size(); i++)
    {
        int diff = num1[i] - borrow;
        if (i < (int)num2.size())
            diff -= num2[i];

        if (diff < 0)
        {
            diff += BASE;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        result.push_back(diff);
    }

    while (result.size() > 1 && result.back() == 0)
        result.pop_back();

    return result;
}

BigInt BigInt::operator+(const BigInt &other) const
{
    BigInt result;
    if ((*this).sign == NONE)
    {
        result = other;
        return result;
    }
    else if (other.sign == NONE)
    {
        result = (*this);
        return result;
    }
    else
    {
        result.blocks.clear();

        if ((*this).sign == other.sign)
        {
            result.blocks = addMagnitudes((*this).blocks, other.blocks);
            result.sign = (*this).sign;
        }
        else
        {
            int cmp = compareMagnitudes(*this, other);
            if (cmp == 0)
            {
                result.sign = NONE;
                result.blocks.push_back(0);
            }
            else if (cmp > 0) // |this| > |other|
            {
                result.blocks = subMagnitudes((*this).blocks, other.blocks);
                result.sign = (*this).sign;
            }
            else // |other| > |this|
            {
                result.blocks = subMagnitudes(other.blocks, (*this).blocks);
                result.sign = other.sign;
            }
        }
    }
    return result;
}

BigInt BigInt::operator-(const BigInt &other) const
{
    BigInt result;
    if ((*this).sign == NONE)
    {
        result.blocks = other.blocks;
        if (other.sign == POSITIVE)
        {
            result.sign = NEGATIVE;
            return result;
        }
        else if (other.sign == NEGATIVE)
        {
            result.sign = POSITIVE;
            return result;
        }
        else
        {
            return result;
        }
    }
    else if (other.sign == NONE)
        return *this;
    else
    {
        result.blocks.clear();

        if ((*this).sign != other.sign)
        {
            result.blocks = addMagnitudes((*this).blocks, other.blocks);
            result.sign = (*this).sign;
        }
        else
        {
            int cmp = compareMagnitudes(*this, other);
            if (cmp == 0)
            {
                result.sign = NONE;
                result.blocks.push_back(0);
            }
            else if (cmp > 0) // |this| > |other|
            {
                result.blocks = subMagnitudes((*this).blocks, other.blocks);
                result.sign = (*this).sign;
            }
            else // |other| > |this|
            {
                result.blocks = subMagnitudes(other.blocks, (*this).blocks);
                result.sign = (SIGN)(other.sign * NEGATIVE);
            }
        }
    }
    return result;
}

// O(n²) grade-school multiplication
vector<int> BigInt::multiplyBaseCase(const vector<int> &num1, const vector<int> &num2) const
{
    int n = num1.size(), m = num2.size();
    vector<int> result(n + m, 0);

    for (int i = 0; i < n; i++)
    {
        long long carry = 0;
        for (int j = 0; j < m; j++)
        {
            long long prod = (long long)num1[i] * num2[j] + result[i + j] + carry;
            result[i + j] = (int)(prod % BASE);
            carry = prod / BASE;
        }
        result[i + m] += (int)carry;
    }

    while (result.size() > 1 && result.back() == 0)
        result.pop_back();

    return result;
}

vector<int> BigInt::shiftBlocks(const vector<int> &v, int shift) const
{
    if (v.size() == 1 && v[0] == 0)
        return v;
    vector<int> result(shift, 0);
    result.insert(result.end(), v.begin(), v.end());
    return result;
}

vector<int> BigInt::Karatsuba(const vector<int> &num1, const vector<int> &num2) const
{
    int n = max(num1.size(), num2.size());
    if (n <= 32)
        return multiplyBaseCase(num1, num2);

    int m = n / 2;

    // Split: num = high * BASE^m + low
    auto splitAt = [](const vector<int> &v, int m)
        -> pair<vector<int>, vector<int>>
    {
        int s = min(m, (int)v.size());
        vector<int> lo(v.begin(), v.begin() + s);
        vector<int> hi(v.begin() + s, v.end());
        if (lo.empty())
            lo.push_back(0);
        if (hi.empty())
            hi.push_back(0);
        return {lo, hi};
    };

    auto [low1, high1] = splitAt(num1, m);
    auto [low2, high2] = splitAt(num2, m);

    vector<int> z0 = Karatsuba(low1, low2);
    vector<int> z2 = Karatsuba(high1, high2);

    // z1 = (low1+high1)(low2+high2) - z0 - z2
    // Karatsuba identity guarantees this is always >= 0
    vector<int> z1 = subMagnitudes(
        subMagnitudes(
            Karatsuba(addMagnitudes(low1, high1),
                      addMagnitudes(low2, high2)),
            z0),
        z2);

    // result = z2*BASE^(2m) + z1*BASE^m + z0
    return addMagnitudes(
        addMagnitudes(shiftBlocks(z2, 2 * m),
                      shiftBlocks(z1, m)),
        z0);
}

BigInt BigInt::operator*(const BigInt &other) const
{
    BigInt result;
    if ((*this).sign == NONE || other.sign == NONE)
        return result;

    result.blocks.clear();
    result.blocks = Karatsuba((*this).blocks, other.blocks);
    result.sign = ((*this).sign == other.sign) ? POSITIVE : NEGATIVE;
    return result;
}

BigInt BigInt::abs() const
{
    BigInt result = (*this);
    if (result.sign == NEGATIVE)
        result.sign = POSITIVE;
    return result;
}

ostream &operator<<(ostream &os, const BigInt &bigInt)
{
    if (bigInt.sign == NEGATIVE)
        os << '-';
    size_t size = bigInt.blocks.size();
    os << bigInt.blocks.back();

    for (int i = size - 2; i >= 0; i--)
    {
        os << setw(BLOCKSIZE) << setfill('0') << bigInt.blocks[i];
    }
    return os;
}
istream &operator>>(istream &is, BigInt &bigInt)
{
    
}

bool BigInt::operator==(const BigInt &other) const
{
    if (((*this).sign ^ other.sign) == 0 && compareMagnitudes((*this), other) == 0)
        return true;
    return false;
}

bool BigInt::operator!=(const BigInt &other) const
{
    if (((*this).sign ^ other.sign) == 0 && compareMagnitudes((*this), other) == 0)
        return false;
    return true;
}

bool BigInt::operator<(const BigInt &other) const
{
    if ((*this).sign == other.sign)
    {
        int res = compareMagnitudes(*this, other);
        return ((*this).sign == POSITIVE) ? res == -1 : res == 1;
    }
    // Different signs: NEGATIVE < NONE < POSITIVE
    if ((*this).sign == NEGATIVE)
        return true;
    if ((*this).sign == NONE)
        return other.sign == POSITIVE;
    return false;
}

bool BigInt::operator>(const BigInt &other) const
{
    if ((*this).sign == other.sign)
    {
        int res = compareMagnitudes(*this, other);
        return ((*this).sign == POSITIVE) ? res == 1 : res == -1;
    }
    if ((*this).sign == POSITIVE)
        return true;
    if ((*this).sign == NONE)
        return other.sign == NEGATIVE;
    return false;
}

bool BigInt::operator<=(const BigInt &other) const
{
    if ((*this) < other || (*this) == other)
        return true;
    return false;
}

bool BigInt::operator>=(const BigInt &other) const
{
    if ((*this) > other || (*this) == other)
        return true;
    return false;
}

void BigInt::trimZeros()
{
    while (blocks.size() > 1 && blocks.back() == 0)
        blocks.pop_back();

    if (blocks.size() == 1 && blocks[0] == 0)
        sign = NONE;
}
