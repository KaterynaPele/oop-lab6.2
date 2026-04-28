//hex.cpp
#include "Hex.h"

//private
void Hex::normalize() {
    while (size > 1 && digits[size - 1] == 0) --size;
    if (size == 1 && digits[0] == 0) sign = 1;
}

void Hex::ensureCapacity(size_t newCap) throw(bad_alloc) {
    if (newCap <= capacity) return;
    unsigned char* nd = new unsigned char[newCap];
    for (size_t i = 0; i < size; ++i) nd[i] = digits[i];
    for (size_t i = size; i < newCap; ++i) nd[i] = 0;
    delete[] digits;
    digits = nd;
    capacity = newCap;
}

int Hex::compareAbs(const Hex& a, const Hex& b) {
    if (a.size < b.size) return -1;
    if (a.size > b.size) return 1;
    for (size_t i = a.size; i-- > 0;) {
        if (a.digits[i] < b.digits[i]) return -1;
        if (a.digits[i] > b.digits[i]) return 1;
    }
    return 0;
}

Hex Hex::addAbs(const Hex& a, const Hex& b) throw(bad_alloc) {
    size_t n = (a.size > b.size ? a.size : b.size);
    Hex r(n + 1);
    r.size = n + 1;
    unsigned carry = 0;
    for (size_t i = 0; i < n; ++i) {
        unsigned av = (i < a.size ? a.digits[i] : 0);
        unsigned bv = (i < b.size ? b.digits[i] : 0);
        unsigned s = av + bv + carry;
        r.digits[i] = (unsigned char)(s & 0xF);
        carry = s >> 4;
    }
    r.digits[n] = (unsigned char)carry;
    r.normalize();
    return r;
}

Hex Hex::subAbs(const Hex& a, const Hex& b) throw(bad_alloc) {
    // |a| >= |b|
    Hex r(a.size);
    r.size = a.size;
    int borrow = 0;
    for (size_t i = 0; i < a.size; ++i) {
        int av = a.digits[i];
        int bv = (i < b.size ? b.digits[i] : 0);
        int d = av - bv - borrow;
        if (d < 0) { d += 16; borrow = 1; }
        else borrow = 0;
        r.digits[i] = (unsigned char)d;
    }
    r.normalize();
    return r;
}

unsigned char Hex::hexCharToDigit(char c) {
    if (c >= '0' && c <= '9') return (unsigned char)(c - '0');
    if (c >= 'A' && c <= 'F') return (unsigned char)(10 + c - 'A');
    if (c >= 'a' && c <= 'f') return (unsigned char)(10 + c - 'a');
    throw invalid_argument("invalid hex char");
}

char Hex::digitToHexChar(unsigned char d) {
    return (d <= 9) ? (char)('0' + d) : (char)('A' + d - 10);
}

//ctors/dtor
Hex::Hex() throw(bad_alloc) : sign(1), size(1), capacity(1) {
    digits = new unsigned char[1];
    digits[0] = 0;
}

Hex::Hex(size_t initialSize) throw(bad_alloc) : sign(1) {
    if (initialSize == 0) initialSize = 1;
    size = capacity = initialSize;
    digits = new unsigned char[capacity];
    for (size_t i = 0; i < capacity; ++i) digits[i] = 0;
    normalize();
}

Hex::Hex(const char* s) throw(bad_alloc) : sign(1), digits(0), size(1), capacity(1) {
    if (!s || s[0] == '\0') s = "0";

    size_t pos = 0;
    if (s[pos] == '+') { sign = 1; ++pos; }
    else if (s[pos] == '-') { sign = -1; ++pos; }

    if (s[pos] == '0' && (s[pos + 1] == 'x' || s[pos + 1] == 'X')) pos += 2;
    while (s[pos] == '0') ++pos;

    if (s[pos] == '\0') {
        sign = 1;
        capacity = size = 1;
        digits = new unsigned char[1];
        digits[0] = 0;
        return;
    }

    size_t len = strlen(s + pos);
    capacity = size = len;
    digits = new unsigned char[capacity];
    for (size_t i = 0; i < len; ++i) {
        digits[i] = hexCharToDigit(s[pos + len - 1 - i]);
    }
    normalize();
}

Hex::Hex(const Hex& other) throw(bad_alloc)
    : sign(other.sign), size(other.size), capacity(other.capacity) {
    digits = new unsigned char[capacity];
    for (size_t i = 0; i < capacity; ++i) digits[i] = (i < size ? other.digits[i] : 0);
}

Hex::~Hex() {
    delete[] digits;
}

//assignment/index
Hex& Hex::operator=(const Hex& other) {
    if (this == &other) return *this;
    unsigned char* nd = new unsigned char[other.capacity];
    for (size_t i = 0; i < other.capacity; ++i) nd[i] = (i < other.size ? other.digits[i] : 0);
    delete[] digits;
    digits = nd;
    sign = other.sign;
    size = other.size;
    capacity = other.capacity;
    return *this;
}

unsigned char& Hex::operator[](size_t index) {
    if (index >= size) throw out_of_range("index out of range");
    return digits[index];
}

const unsigned char& Hex::operator[](size_t index) const {
    if (index >= size) throw out_of_range("index out of range");
    return digits[index];
}

//resize ops
void Hex::push_back(unsigned char digit) {
    if (digit > 15) throw invalid_argument("digit must be 0..15");
    if (size == capacity) ensureCapacity(capacity * 2 + 1);
    digits[size++] = digit;
    normalize();
}

void Hex::pop_back() {
    if (size <= 1) { digits[0] = 0; sign = 1; size = 1; return; }
    --size;
    normalize();
}

//conversions
void Hex::toCString(char* out, size_t outSize) const {
    if (!out || outSize == 0) return;
    size_t need = (sign < 0 ? 1 : 0) + 2 + size + 1; // -,0x,digits,\0
    if (outSize < need) throw length_error("buffer too small");

    size_t p = 0;
    if (sign < 0 && !(size == 1 && digits[0] == 0)) out[p++] = '-';
    out[p++] = '0'; out[p++] = 'x';
    for (size_t i = size; i-- > 0;) out[p++] = digitToHexChar(digits[i]);
    out[p] = '\0';
}

Hex::operator double() const {
    long double v = 0.0;
    for (size_t i = size; i-- > 0;) v = v * 16.0 + digits[i];
    if (sign < 0) v = -v;
    return (double)v;
}

//unary
Hex Hex::operator+() const { return *this; }

Hex Hex::operator-() const {
    Hex t(*this);
    if (!(t.size == 1 && t.digits[0] == 0)) t.sign = -t.sign;
    return t;
}

Hex& Hex::operator++() { *this += Hex("1"); return *this; }
Hex Hex::operator++(int) { Hex old(*this); ++(*this); return old; }
Hex& Hex::operator--() { *this -= Hex("1"); return *this; }
Hex Hex::operator--(int) { Hex old(*this); --(*this); return old; }

//arithmetic
Hex operator+(const Hex& a, const Hex& b) throw(bad_alloc) {
    if (a.sign == b.sign) {
        Hex r = Hex::addAbs(a, b);
        r.sign = a.sign;
        r.normalize();
        return r;
    }
    int cmp = Hex::compareAbs(a, b);
    if (cmp == 0) return Hex("0");
    if (cmp > 0) {
        Hex r = Hex::subAbs(a, b);
        r.sign = a.sign;
        r.normalize();
        return r;
    }
    else {
        Hex r = Hex::subAbs(b, a);
        r.sign = b.sign;
        r.normalize();
        return r;
    }
}

Hex operator-(const Hex& a, const Hex& b) throw(bad_alloc) { return a + (-b); }

Hex operator*(const Hex& a, const Hex& b) throw(bad_alloc) {
    Hex r(a.size + b.size);
    r.size = a.size + b.size;
    for (size_t i = 0; i < r.size; ++i) r.digits[i] = 0;

    for (size_t i = 0; i < a.size; ++i) {
        unsigned carry = 0;
        for (size_t j = 0; j < b.size; ++j) {
            size_t idx = i + j;
            unsigned cur = r.digits[idx] + a.digits[i] * b.digits[j] + carry;
            r.digits[idx] = (unsigned char)(cur & 0xF);
            carry = cur >> 4;
        }
        size_t idx = i + b.size;
        while (carry) {
            unsigned cur = r.digits[idx] + carry;
            r.digits[idx] = (unsigned char)(cur & 0xF);
            carry = cur >> 4;
            ++idx;
        }
    }

    r.sign = (a.sign == b.sign ? 1 : -1);
    r.normalize();
    return r;
}

//просте (повільне) ділення
Hex operator/(const Hex& a, const Hex& b) throw(bad_alloc) {
    if (b.size == 1 && b.digits[0] == 0) throw domain_error("division by zero");

    Hex aa(a); aa.sign = 1;
    Hex bb(b); bb.sign = 1;
    if (Hex::compareAbs(aa, bb) < 0) return Hex("0");

    Hex q("0"), one("1"), r(aa);
    while (Hex::compareAbs(r, bb) >= 0) {
        r = r - bb;
        q = q + one;
    }
    q.sign = (a.sign == b.sign ? 1 : -1);
    q.normalize();
    return q;
}

Hex operator%(const Hex& a, const Hex& b) throw(bad_alloc) {
    if (b.size == 1 && b.digits[0] == 0) throw domain_error("mod by zero");
    Hex q = a / b;
    Hex r = a - q * b;
    r.normalize();
    return r;
}

Hex& Hex::operator+=(const Hex& rhs) throw(bad_alloc) { *this = *this + rhs; return *this; }
Hex& Hex::operator-=(const Hex& rhs) throw(bad_alloc) { *this = *this - rhs; return *this; }
Hex& Hex::operator*=(const Hex& rhs) throw(bad_alloc) { *this = *this * rhs; return *this; }
Hex& Hex::operator/=(const Hex& rhs) throw(bad_alloc) { *this = *this / rhs; return *this; }
Hex& Hex::operator%=(const Hex& rhs) throw(bad_alloc) { *this = *this % rhs; return *this; }

//compare
bool operator==(const Hex& a, const Hex& b) {
    if (a.sign != b.sign || a.size != b.size) return false;
    for (size_t i = 0; i < a.size; ++i) if (a.digits[i] != b.digits[i]) return false;
    return true;
}
bool operator!=(const Hex& a, const Hex& b) { return !(a == b); }

bool operator<(const Hex& a, const Hex& b) {
    if (a.sign != b.sign) return a.sign < b.sign;
    int cmp = Hex::compareAbs(a, b);
    return (a.sign > 0) ? (cmp < 0) : (cmp > 0);
}
bool operator<=(const Hex& a, const Hex& b) { return (a < b) || (a == b); }
bool operator>(const Hex& a, const Hex& b) { return !(a <= b); }
bool operator>=(const Hex& a, const Hex& b) { return !(a < b); }

//I/O
ostream& operator<<(ostream& os, const Hex& h) {
    char buf[4096];
    h.toCString(buf, sizeof(buf));
    os << buf;
    return os;
}

istream& operator>>(istream& is, Hex& h) {
    char buf[4096];
    is >> buf;
    Hex tmp(buf);
    h = tmp;
    return is;
}
