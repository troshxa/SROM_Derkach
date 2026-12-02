#include "tests.h"
#include "gf173.h"
#include <cstdio>
#include <random>
#include <string>

static std::mt19937_64 rng(20261202);


static gf173Element RandomElement(){
    gf173Element x = {{ rng(), rng(), rng() & ((1ULL << (M - 128)) - 1) }};
    return x;
}

static gf173Element RandomNonZero(){
    gf173Element x;
    do x = RandomElement(); while (x == zero());
    return x;
}

static gf173Element Bits(const std::string& s){ gf173Element a = {}; FromString(s, a); return a; }

static void Show(const char* name, const gf173Element& x){
    printf("  %s = %s\n", name, ToString(x).c_str());
}

static int failed = 0;

static void Report(const char* name, bool ok){
    printf("%s: %s\n\n", name, ok ? "Passed!" : "Failed!");
    if (!ok) failed++;
}

template <class F>
static bool ForRandom(int count, F check){
    for (int t = 0; t < count; t++)
        if (!check()) return false;
    return true;
}

const int RANDOM = 1000;


static const gf173Element ORDER = {{ ~0ULL, ~0ULL, (1ULL << (M - 128)) - 1 }};

int runTests(){
    printf("--- Running Tests: GF(2^%d), p(x) = x^173 + x^10 + x^2 + x + 1 ---\n\n", M);
    failed = 0;

    
    gf173Element a = Bits("11100000011011011101011101100010011101111011100000010111111110011010010011101010011111000011101101010101000111001110000101011100111011001111100101010111001110101111000101110");
    gf173Element b = Bits("00111100011111000101111101001011110010100110100111100100101011010110100100000100000011001111011010110101101101110011100010101100010101000000000100001111101100100010101000100");
    gf173Element c = Bits("11011010101100000100100111111001101101110101110001110110010100111001101100101011110010110010111000000111111100100110100110001011111000110100000000010001011011101000110001101");
    Show("a", a); Show("b", b); Show("c", c);
    printf("\n");


    Show("0    ", zero());
    Show("1    ", one());
    Show("a + b", a + b);
    Report("Test 1 [a + b, a + 0 == a, a * 1 == a, a * 0 == 0, a + a == 0]",
           a + b == Bits("11011100000100011000100000101001101111011101000111110011010101001100110111101110011100001100110111100000101010111101100111110000101110001111100001011000100010001101101101010") &&
           ForRandom(RANDOM, []{
               gf173Element x = RandomElement();
               return x + zero() == x && x * one() == x && x * zero() == zero() && x + x == zero();
           }));


    gf173Element x172 = {{ 0, 0, 1ULL << (172 - 128) }}, x1 = {{ 2 }};
    Show("a * b        ", a * b);
    Show("(a + b) * c  ", (a + b) * c);
    Show("b * c + c * a", b * c + c * a);
    Show("x^172 * x    ", x172 * x1);
    Report("Test 2 [a * b, (a + b) * c == b * c + c * a, a * b == b * a, (a * b) * c == a * (b * c), x^172 * x == x^10 + x^2 + x + 1]",
           a * b == Bits("01111001111101111011110111100100111101110111101101110001010001011000001011000111110111110100001011010110011011010110101011010010111110100110010010101010000001101001010110000") &&
           (a + b) * c == Bits("11110101110011100011110111010110111100011010110100000001100010010100000011001100100111100000100000001110110101011111010010010000111010111101000100000011111010110010001111000") &&
           (a + b) * c == b * c + c * a &&
           x172 * x1 == Bits("10000000111") &&
           ForRandom(RANDOM, []{
               gf173Element x = RandomElement(), y = RandomElement(), z = RandomElement();
               return (x + y) * z == y * z + z * x && x * y == y * x && (x * y) * z == x * (y * z);
           }));


    Show("a^2  ", Square(a));
    Show("a * a", a * a);
    Report("Test 3 [a^2, Square(a) == a * a]",
           Square(a) == Bits("10101100111110011000101011010000110000110001000101110110110010000001110001010101110100000100111001011000100101111000110111110100001111011000100000110111000000110001110110101") &&
           ForRandom(RANDOM, []{
               gf173Element x = RandomElement();
               return Square(x) == x * x;
           }));


    printf("  Tr(a) = %d, Tr(b) = %d, Tr(c) = %d, Tr(0) = %d, Tr(1) = %d\n",
           Trace(a), Trace(b), Trace(c), Trace(zero()), Trace(one()));
    Report("Test 4 [Tr(x) in {0, 1}, Tr(a + b) == Tr(a) + Tr(b), Tr(a^2) == Tr(a), Tr(1) == m mod 2]",
           Trace(a) == 0 && Trace(b) == 1 && Trace(c) == 0 &&
           Trace(zero()) == 0 && Trace(one()) == M % 2 &&
           ForRandom(RANDOM, []{
               gf173Element x = RandomElement(), y = RandomElement();
               int tx = Trace(x);
               return (tx == 0 || tx == 1) && Trace(x + y) == (tx ^ Trace(y)) && Trace(Square(x)) == tx;
           }));


    Show("a^b          ", Pow(a, b));
    Show("a^(2^173 - 1)", Pow(a, ORDER));
    Report("Test 5 [a^b, d^(2^m - 1) == 1 (d != 0), d^0 == 1, d^1 == d, d^2 == d * d, d^3 == d * d * d]",
           Pow(a, b) == Bits("01001000110111101001101111001111001100100111001010010110101110111000111010111001011101000100110110111101001100111100000110110101001001010111001001101001010110000111111001111") &&
           Pow(a, ORDER) == one() &&
           ForRandom(100, []{
               gf173Element d = RandomNonZero();
               gf173Element e0 = {{ 0 }}, e1 = {{ 1 }}, e2 = {{ 2 }}, e3 = {{ 3 }};
               return Pow(d, ORDER) == one() && Pow(d, e0) == one() && Pow(d, e1) == d &&
                      Pow(d, e2) == d * d && Pow(d, e3) == d * d * d;
           }));


    gf173Element inv = Inverse(a);
    Show("a^-1      ", inv);
    Show("a * a^-1  ", a * inv);
    Report("Test 6 [a^-1, a * a^-1 == 1, (a^-1)^-1 == a, a^-1 == a^(2^m - 2), 1^-1 == 1]",
           inv == Bits("11000010011001110001101110000110111000010011011111001111100111110101100000101000000111101100100011111001100011101010010111000111001110001101111001010110101111110000100000110") &&
           a * inv == one() && Inverse(one()) == one() &&
           ForRandom(100, []{
               gf173Element d = RandomNonZero(), di = Inverse(d);
               gf173Element exp = ORDER; exp.d[0] ^= 1;          // 2^173 - 2
               return d * di == one() && Inverse(di) == d && Pow(d, exp) == di;
           }));


    gf173Element tmp = a;
    Report("Test 7 [FromString(ToString(a)) == a, length == m, short strings, invalid input rejected]",
           ToString(a).size() == (size_t)M &&
           ToString(one()) == std::string(M - 1, '0') + "1" &&
           Bits("10") == x1 &&
           !FromString("", tmp) && !FromString(std::string(M + 1, '0'), tmp) && !FromString("1021", tmp) &&
           tmp == a &&
           ForRandom(RANDOM, []{
               gf173Element x = RandomElement(), y;
               return FromString(ToString(x), y) && y == x;
           }));

    printf("%s (failed: %d)\n------------------------------\n\n",
           failed ? "SOME TESTS FAILED" : "All tests passed", failed);
    return failed;
}
