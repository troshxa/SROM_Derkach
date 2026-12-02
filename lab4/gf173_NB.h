#pragma once
#include <cstdint>
#include <string>

const int M = 173;
const uint64_t TOP_MASK = (1ULL << (M - 128)) - 1; 
const int P = 2 * M + 1;

struct gfNB173Element
{
    uint64_t d[3];
};

void initNB();

gfNB173Element zero();
gfNB173Element one();
gfNB173Element operator+(const gfNB173Element& a, const gfNB173Element& b);
gfNB173Element operator*(const gfNB173Element& a, const gfNB173Element& b);
int trace(const gfNB173Element& a);
gfNB173Element square(const gfNB173Element& a);

gfNB173Element rotl1(const gfNB173Element& a);
gfNB173Element rotr1(const gfNB173Element& a);

gfNB173Element pow(const gfNB173Element& a, const gfNB173Element& n);
gfNB173Element inverse(const gfNB173Element& a);

bool operator==(const gfNB173Element& a, const gfNB173Element& b);
bool operator!=(const gfNB173Element& a, const gfNB173Element& b);

std::string toString(const gfNB173Element& a);
bool fromString(const std::string& s, gfNB173Element& a);
bool expFromString(const std::string& s, gfNB173Element& n);   // показник: старший біт зліва