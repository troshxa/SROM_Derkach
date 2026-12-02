#include "tests.h"
#include "benchmarks.h"
#include "gf173.h"
#define NOMINMAX
#include <windows.h>
#include <cstdio>

static void Show(const char* name, const gf173Element& x){
    printf("%s = %s\n", name, ToString(x).c_str());
}

int main(){
    SetConsoleOutputCP(CP_UTF8);

    gf173Element A, B, N;
    FromString("11110010100000000100111111011010000100110100011001011110001011111010011111010011010110001001010111111000100100111111111010101011011011111011111000100010000011010110011001111", A);
    FromString("10011101011001011000010100010100110101011101100101111101100011111011000001011011110011010110011100000001010001000010011111110000010111011110001011110011100101000011011110111", B);
    FromString("10100010011010110101001100101011100000010001110100111100001001011101011011101100010011100100010100000011011101010010111000011111011000010001010110100110000101011000110110011", N);

    printf("GF(2^%d), p(x) = x^173 + x^10 + x^2 + x + 1\n\n", M);
    printf("p    = 1%s\n", ToString(P).c_str());  
    Show("A   ", A);
    Show("B   ", B);
    printf("\n");

    Show("0   ", zero());
    Show("1   ", one());
    Show("A+B ", A + B);
    Show("A*B ", A * B);
    Show("A^2 ", Square(A));
    Show("A^-1", Inverse(A));
    Show("A^N ", Pow(A, N));
    printf("Tr(A) = %d\n", Trace(A));
    printf("Tr(B) = %d\n\n", Trace(B));

    int failed = runTests();
    runBenchmarks();
    return failed;
}
