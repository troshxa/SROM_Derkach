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

    gf173Element A, B;
    FromString("11100000011011011101011101100010011101111011100000010111111110011010010011101010011111000011101101010101000111001110000101011100111011001111100101010111001110101111000101110", A);
    FromString("00111100011111000101111101001011110010100110100111100100101011010110100100000100000011001111011010110101101101110011100010101100010101000000000100001111101100100010101000100", B);

    printf("GF(2^%d), p(x) = x^173 + x^10 + x^2 + x + 1\n\n", M);
    Show("p   ", P);
    Show("A   ", A);
    Show("B   ", B);
    printf("\n");

    Show("0   ", zero());
    Show("1   ", one());
    Show("A+B ", A + B);
    Show("A*B ", A * B);
    Show("A^2 ", Square(A));
    Show("A^B ", Pow(A, B));
    Show("A^-1", Inverse(A));
    printf("Tr(A) = %d\n", Trace(A));
    printf("Tr(B) = %d\n\n", Trace(B));

    int failed = runTests();
    runBenchmarks();
    return failed;
}
