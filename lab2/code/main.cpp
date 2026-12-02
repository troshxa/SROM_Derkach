#include "tests.h"
#include "benchmarks.h"
#include "bignumarifmetic.h"
#define NOMINMAX
#include <windows.h>
#include <cstdio>

int main(){
    SetConsoleOutputCP(CP_UTF8);


    BigNum A, B, N;
    FromHex("0x3748e77ed5e4ace5cc888d6f82e177498920f3cbcf72ca436d9b6b67f427ff855addcf7cf471cb9acceb2fa76c9b937ff20cf134aac2390b7c9e9c8a70e128bf54032373696f4a3c16f8fee09a8fbd0214f34b0db227a201fdc8daa14acf19a16862ad7960992b23a3c7757f96d19dd2f23cd8375a3e2745e671886d7b1ba8d6", A);
    FromHex("0x8d288a9ab6cb2e3a40f6e8ec94935afad4107bbe30657b64803fda7ac4a3ea8cac9400803815113d97592335a6f12e7042f8a9e0471f313afc4fc587dcdd73a04bfb83929742ea62f8f2a84e03d15af7593b6396cf100ecc7fee70d722020733b263b9717932b71cea8c73a29b67542a5e54102b03a69c1ffb4f4d3d3d05bb93", B);
    FromHex("0x8faf8b99a498bd450200be77347b0ec5bde194124f3f489b32a4177816ed6f7dd7e428ef042c65aa03d6228219d65ce37d53d7ffb3104d70ab1f6650adfb5b4315c59405ef083e004b69e1a94f1bad7e75b7bd077dce5996e6c7065e97f82e285ff11b03f17eaab866cec54fb692b9ae341961eee14f5f354d0ab974b90c5bd7", N);

    printf("A = %s\n", ToHex(A).c_str());
    printf("B = %s\n", ToHex(B).c_str());
    printf("N = %s\n\n", ToHex(N).c_str());

    printf("gcd(A, B) = %s\n\n", ToHex(LongGcd(A, B)).c_str());
    printf("lcm(A, B) = %s\n\n", ToHex(LongLcm(A, B)).c_str());

    BigNum q;
    LongDivMod(A, N, q, A);
    LongDivMod(B, N, q, B);

    BigNum mu = BarrettMu(N);
    BigNum sum, diff, prod, pw;
    LongAddMod(A, B, N, sum);
    LongSubMod(A, B, N, diff);          
    LongMulMod(A, B, N, mu, prod);      
    LongPowerMod(A, B, N, mu, pw);     

    printf("A + B mod N = %s\n\n", ToHex(sum).c_str());
    printf("A - B mod N = %s\n\n", ToHex(diff).c_str());
    printf("A * B mod N = %s\n\n", ToHex(prod).c_str());
    printf("A ^ B mod N = %s\n\n", ToHex(pw).c_str());

    // int failed = runTests();
    runBenchmarks();
   //return failed;
}
