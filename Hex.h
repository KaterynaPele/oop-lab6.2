//hex.h
#ifndef HEX_H
#define HEX_H

#include <iostream>
#include <stdexcept>
#include <new>
#include <cstddef>
#include <cstring>

using namespace std;

class Hex {
private:
    int sign;
    unsigned char* digits;
    size_t size;
    size_t capacity;

    void normalize();
    void ensureCapacity(size_t newCap) throw(bad_alloc);

    static int compareAbs(const Hex& a, const Hex& b);
    static Hex addAbs(const Hex& a, const Hex& b) throw(bad_alloc);
    static Hex subAbs(const Hex& a, const Hex& b) throw(bad_alloc);

    static unsigned char hexCharToDigit(char c);
    static char digitToHexChar(unsigned char d);

public:
    Hex() throw(bad_alloc);
    explicit Hex(size_t initialSize) throw(bad_alloc);
    Hex(const char* hexStr) throw(bad_alloc);
    Hex(const Hex& other) throw(bad_alloc);
    ~Hex();

    template<typename It>
    Hex(It first, It last) throw(bad_alloc) : sign(1), digits(0), size(0), capacity(0) {
        size_t n = 0;
        for (It it = first; it != last; ++it) ++n;
        if (n == 0) n = 1;
        capacity = size = n;
        digits = new unsigned char[capacity];
        for (size_t i = 0; i < capacity; ++i) digits[i] = 0;

        if (n == 1 && first == last) {
            digits[0] = 0;
        }
        else {
            size_t i = 0;
            for (It it = first; it != last; ++it, ++i) {
                unsigned char d = (unsigned char)(*it);
                if (d > 15) throw invalid_argument("digit must be 0..15");
                digits[i] = d;
            }
        }
        normalize();
    }

    Hex& operator=(const Hex& other);

    unsigned char& operator[](size_t index);
    const unsigned char& operator[](size_t index) const;

    void push_back(unsigned char digit); // 0..15
    void pop_back();

    void toCString(char* out, size_t outSize) const;
    operator double() const;

    Hex operator+() const;
    Hex operator-() const;
    Hex& operator++();
    Hex operator++(int);
    Hex& operator--();
    Hex operator--(int);

    friend Hex operator+(const Hex& a, const Hex& b) throw(bad_alloc);
    friend Hex operator-(const Hex& a, const Hex& b) throw(bad_alloc);
    friend Hex operator*(const Hex& a, const Hex& b) throw(bad_alloc);
    friend Hex operator/(const Hex& a, const Hex& b) throw(bad_alloc);
    friend Hex operator%(const Hex& a, const Hex& b) throw(bad_alloc);

    Hex& operator+=(const Hex& rhs) throw(bad_alloc);
    Hex& operator-=(const Hex& rhs) throw(bad_alloc);
    Hex& operator*=(const Hex& rhs) throw(bad_alloc);
    Hex& operator/=(const Hex& rhs) throw(bad_alloc);
    Hex& operator%=(const Hex& rhs) throw(bad_alloc);

    friend bool operator==(const Hex& a, const Hex& b);
    friend bool operator!=(const Hex& a, const Hex& b);
    friend bool operator<(const Hex& a, const Hex& b);
    friend bool operator<=(const Hex& a, const Hex& b);
    friend bool operator>(const Hex& a, const Hex& b);
    friend bool operator>=(const Hex& a, const Hex& b);

    friend ostream& operator<<(ostream& os, const Hex& h);
    friend istream& operator>>(istream& is, Hex& h);
};

#endif
