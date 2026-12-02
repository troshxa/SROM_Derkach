#include "tests.h"
#include "benchmarks.h"
#include "gf173_NB.h"
#define NOMINMAX
#include <windows.h>
#include <cstdio>

static void Show(const char* name, const gfNB173Element& x){
    printf("%s = %s\n", name, toString(x).c_str());
}


static bool CheckONB(){
    bool prime = P > 1;
    for (int d = 2; d * d <= P; d++)
        if (P % d == 0) { prime = false; break; }

    int k = 1, x = 2 % P;                    
    while (x != 1) { x = x * 2 % P; k++; }

    bool a = (k == 2 * M);
    bool b = (P % 4 == 3) && (k == M);

    printf("ONB existence check for m = %d:\n", M);
    printf("  p = 2m + 1 = %d, prime: %s\n", P, prime ? "yes" : "no");
    printf("  ord_p(2) = k = %d, 2m = %d, p mod 4 = %d\n", k, 2 * M, P % 4);
    printf("  a) k == 2m: %s\n", a ? "yes" : "no");
    printf("  b) p = 3 mod 4 and k == m: %s\n", b ? "yes" : "no");
    printf("  => optimal normal basis of type 2 %s\n\n", (prime && (a || b)) ? "EXISTS" : "does NOT exist");
    return prime && (a || b);
}

int main(){
    SetConsoleOutputCP(CP_UTF8);

    if (!CheckONB()) return 1;
    initNB();

    gfNB173Element A, B, N;
    fromString("10111111110001111111111010000001010101010110001010010001010000000010100010011011100100000011000110000101100111101000010011100011001001011000111000100001001010110110110000100", A);
    fromString("00001000001010000011001001010100111101111110011101001000000100101001001111100111100011010100111111101001000011111101010000010011100011010001100000111110010100110110100110000", B);
    const char* Nstr = "00110000101110001011111100111101001100101110111110010111111111110101111101111100011111001000000000011000110111110001101101110011000100100011111010100111000101011110011010101";
    expFromString(Nstr, N);

    Show("A   ", A);
    Show("B   ", B);
    printf("N    = %s\n", Nstr);
    printf("\n");

    Show("0   ", zero());
    Show("1   ", one());
    Show("A+B ", A + B);
    Show("A*B ", A * B);
    Show("A^2 ", square(A));
    Show("A^-1", inverse(A));
    Show("A^N ", pow(A, N));
    printf("Tr(A) = %d\n", trace(A));
    printf("Tr(B) = %d\n\n", trace(B));

    int failed = runTests();
    runBenchmarks();
    return failed;
}
