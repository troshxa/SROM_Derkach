#include "tests.h"
#include "gf173_NB.h"
#include <cstdio>
#include <random>
#include <string>

static std::mt19937_64 rng(20261202);

static gfNB173Element RandomElement(){
    gfNB173Element x = {{ rng(), rng(), rng() & TOP_MASK }};
    return x;
}

static gfNB173Element RandomNonZero(){
    gfNB173Element x;
    do x = RandomElement(); while (x == zero());
    return x;
}

static gfNB173Element Bits(const std::string& s){ gfNB173Element a = {}; fromString(s, a); return a; }

static void Show(const char* name, const gfNB173Element& x){
    printf("  %s = %s\n", name, toString(x).c_str());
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

const int RANDOM = 100;


static const gfNB173Element ORDER = {{ ~0ULL, ~0ULL, TOP_MASK }};

int runTests(){
    printf("--- Running Tests: GF(2^%d), optimal normal basis, p = %d ---\n\n", M, P);
    failed = 0;

   
    gfNB173Element a = Bits("01000001101000011111011101011010111011000111111111011010110100010010011001100110111001100010110000111011110011010111101111010001000100011011000001110101100111111010001001011");
    gfNB173Element b = Bits("10001101010110110011100101100110100001001100010011000100101000110010100010110010111000011011110011111111010010000100011110010010100110100100100010000110010001111011101101111");
    gfNB173Element c = Bits("01110100110111011111100110011001010000000011110010100011100111100011000111010101001000010101010100000100100001101001101010101111011001110111100101101010100001101101010110000");
    Show("a", a); Show("b", b); Show("c", c);
    printf("\n");


    Show("0    ", zero());
    Show("1    ", one());
    Show("a + b", a + b);
    Report("Test 1 [a + b, a + 0 == a, a * 1 == a, a * 0 == 0, a + a == 0]",
           a + b == Bits("11001100111110101100111000111100011010001011101100011110011100100000111011010100000001111001000011000100100001010011110001000011100010111111100011110011110110000001100100100") &&
           ForRandom(RANDOM, []{
               gfNB173Element x = RandomElement();
               return x + zero() == x && x * one() == x && x * zero() == zero() && x + x == zero();
           }));


    Show("a * b        ", a * b);
    Show("(a + b) * c  ", (a + b) * c);
    Show("b * c + c * a", b * c + c * a);
    Report("Test 2 [a * b, (a + b) * c == b * c + c * a, a * b == b * a, (a * b) * c == a * (b * c)]",
           a * b == Bits("11001111011100101110010101000101100010101111101100001011001101101101110010110010100111001100110011100111101110110011111011100110100000010001000011000101111011101101011101100") &&
           (a + b) * c == Bits("10010010101011100101000010000011101110001101011110100101111100011010100101101011000010100000111001011100101100000101011100101000001101110101101000011000000001010000101100010") &&
           (a + b) * c == b * c + c * a &&
           ForRandom(RANDOM, []{
               gfNB173Element x = RandomElement(), y = RandomElement(), z = RandomElement();
               return (x + y) * z == y * z + z * x && x * y == y * x && (x * y) * z == x * (y * z);
           }));


    Show("a^2  ", square(a));
    Show("a * a", a * a);
    Report("Test 3 [a^2 (cyclic shift right), square(a) == a * a, x^(2^m) == x]",
           square(a) == Bits("10100000110100001111101110101101011101100011111111101101011010001001001100110011011100110001011000011101111001101011110111101000100010001101100000111010110011111101000100101") &&
           ForRandom(RANDOM, []{
               gfNB173Element x = RandomElement(), y = x;
               for (int i = 0; i < M; i++) y = square(y);
               return square(x) == x * x && y == x;
           }));


    printf("  Tr(a) = %d, Tr(b) = %d, Tr(c) = %d, Tr(0) = %d, Tr(1) = %d\n",
           trace(a), trace(b), trace(c), trace(zero()), trace(one()));
    Report("Test 4 [Tr(x) in {0, 1}, Tr(a + b) == Tr(a) + Tr(b), Tr(a^2) == Tr(a), Tr(1) == m mod 2]",
           trace(a) == 0 && trace(b) == 0 && trace(c) == 1 &&
           trace(zero()) == 0 && trace(one()) == M % 2 &&
           ForRandom(RANDOM, []{
               gfNB173Element x = RandomElement(), y = RandomElement();
               int tx = trace(x);
               return (tx == 0 || tx == 1) && trace(x + y) == (tx ^ trace(y)) && trace(square(x)) == tx;
           }));


    Show("a^b          ", pow(a, b));
    Show("a^(2^173 - 1)", pow(a, ORDER));
    Report("Test 5 [a^b, d^(2^m - 1) == 1 (d != 0), d^0 == 1, d^1 == d, d^2 == d * d]",
           pow(a, b) == Bits("11100111110101110100110101011100101100000000100001100101111110110011011110110001011001100101001111000101100110010001001010101101100001010100011000111001101101011110111001001") &&
           pow(a, ORDER) == one() &&
           ForRandom(20, []{
               gfNB173Element d = RandomNonZero();
               gfNB173Element e0 = {{ 0 }}, e1 = {{ 1 }}, e2 = {{ 2 }};
               return pow(d, ORDER) == one() && pow(d, e0) == one() && pow(d, e1) == d && pow(d, e2) == d * d;
           }));


    gfNB173Element inv = inverse(a);
    Show("a^-1    ", inv);
    Show("a * a^-1", a * inv);
    Report("Test 6 [a^-1 (Itoh-Tsujii), a * a^-1 == 1, (a^-1)^-1 == a, a^-1 == a^(2^m - 2)]",
           inv == Bits("10111011101001100010100001000001000000010000010101111001111100011000101100101101110111100101010000001000010011101101101100110111000101011010001110110111111111001111101100110") &&
           a * inv == one() && inverse(one()) == one() &&
           ForRandom(20, []{
               gfNB173Element d = RandomNonZero(), di = inverse(d);
               gfNB173Element exp = ORDER; exp.d[0] ^= 1;          // 2^173 - 2
               return d * di == one() && inverse(di) == d && pow(d, exp) == di;
           }));


    gfNB173Element tmp = a;
    Report("Test 7 [fromString(toString(a)) == a, length == m, invalid input rejected]",
           toString(a).size() == (size_t)M &&
           toString(one()) == std::string(M, '1') &&
           !fromString("", tmp) && !fromString("101", tmp) &&
           !fromString(std::string(M + 1, '0'), tmp) && !fromString(std::string(M - 1, '0') + "2", tmp) &&
           ForRandom(RANDOM, []{
               gfNB173Element x = RandomElement(), y;
               return fromString(toString(x), y) && y == x;
           }));

    printf("%s (failed: %d)\n------------------------------\n\n",
           failed ? "SOME TESTS FAILED" : "All tests passed", failed);
    return failed;
}
