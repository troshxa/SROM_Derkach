#pragma once
#include <cstdint>
#include <string>

const int M = 173;
const int tail[4] = { 10, 2, 1, 0 }; 

struct gf173Element
{
    uint64_t d[3];
};
struct gf173Wide
{
    uint64_t d[6];
};


// p(x) = x^173 + x^10 + x^2 + x + 1
const gf173Element P = { {
    (1ULL << 10) | (1ULL << 2) | (1ULL << 1) | 1ULL,   
    0,                                                 
    1ULL << 45                                                                          
} };

gf173Element zero();
gf173Element one();

gf173Element operator+(const gf173Element& a, const gf173Element& b);
gf173Element Reduce(gf173Wide t);
gf173Element operator*(const gf173Element& a, const gf173Element& b);
gf173Element Square(const gf173Element& a);

int Trace(const gf173Element& a);
gf173Element Pow(const gf173Element& a, const gf173Element& n);
gf173Element Inverse(const gf173Element& a);
bool operator==(const gf173Element& a, const gf173Element& b);
bool operator!=(const gf173Element& a, const gf173Element& b);

std::string ToString(const gf173Element& a);
bool FromString(const std::string& s, gf173Element& a);


