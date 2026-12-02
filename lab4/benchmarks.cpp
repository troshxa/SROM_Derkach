#include "benchmarks.h"
#include "gf173_NB.h"
#include <cstdio>
#include <chrono>
#include <random>
#include <string>
#include <intrin.h>

static std::mt19937_64 rng(20261202);

static gfNB173Element RandomElement(){
    gfNB173Element x = {{ rng(), rng(), rng() & TOP_MASK }};
    return x;
}

const int POOL = 256;
const int MASK = POOL - 1;

static gfNB173Element A[POOL], B[POOL], E[POOL];
static std::string    S[POOL];

static volatile uint64_t sink;

template <class F>
static void Bench(const char* name, int iterations, F op){
    for (int i = 0; i < iterations / 10 + 1; i++) op(i);
    auto start = std::chrono::steady_clock::now();
    uint64_t c0 = __rdtsc();
    for (int i = 0; i < iterations; i++) op(i);
    uint64_t c1 = __rdtsc();
    auto end = std::chrono::steady_clock::now();
    double ns = std::chrono::duration<double, std::nano>(end - start).count() / iterations;
    printf("| %-28s | %10d | %12.1f | %12.0f |\n", name, iterations, ns, (double)(c1 - c0) / iterations);
}

static void Header(const char* title){
    printf("\n%s\n", title);
    printf("| %-28s | %10s | %12s | %12s |\n", "Operation", "Iterations", "ns / op", "cycles / op");
    printf("|------------------------------|------------|--------------|--------------|\n");
}

void runBenchmarks(){
    printf("--- Running Benchmarks: GF(2^%d) in ONB, %d random elements ---\n", M, POOL);

    for (int i = 0; i < POOL; i++){
        A[i] = RandomElement();
        B[i] = RandomElement();
        E[i] = RandomElement();
        if (A[i] == zero()) A[i] = one();
        S[i] = toString(A[i]);
    }

    gfNB173Element EXP = one(); EXP.d[0] ^= 1;     

    Header("Field operations");
    Bench("zero()", 10000000, [&](int i){
        sink = sink ^ zero().d[i % 3]; });
    Bench("one()", 10000000, [&](int i){
        sink = sink ^ one().d[i % 3]; });
    Bench("a + b", 10000000, [&](int i){
        sink = sink ^ (A[i & MASK] + B[i & MASK]).d[0]; });
    Bench("a * b", 20000, [&](int i){
        sink = sink ^ (A[i & MASK] * B[i & MASK]).d[0]; });
    Bench("square(a)", 10000000, [&](int i){
        sink = sink ^ square(A[i & MASK]).d[0]; });
    Bench("trace(a)", 10000000, [&](int i){
        sink = sink ^ (uint64_t)trace(A[i & MASK]); });
    Bench("pow(a, e), 173-bit e", 200, [&](int i){
        sink = sink ^ pow(A[i & MASK], E[i & MASK]).d[0]; });
    Bench("inverse(a) (Itoh-Tsujii)", 2000, [&](int i){
        sink = sink ^ inverse(A[i & MASK]).d[0]; });
    Bench("toString(a)", 300000, [&](int i){
        sink = sink ^ (uint64_t)toString(A[i & MASK])[i % M]; });
    Bench("fromString(s)", 300000, [&](int i){
        gfNB173Element x; fromString(S[i & MASK], x); sink = sink ^ x.d[0]; });

    Header("Squaring vs multiplication");
    Bench("a * a", 20000, [&](int i){
        sink = sink ^ (A[i & MASK] * A[i & MASK]).d[0]; });
    Bench("square(a)", 10000000, [&](int i){
        sink = sink ^ square(A[i & MASK]).d[0]; });

    Header("Inverse: Itoh-Tsujii vs a^(2^m - 2)");
    Bench("inverse(a) (Itoh-Tsujii)", 2000, [&](int i){
        sink = sink ^ inverse(A[i & MASK]).d[0]; });
    Bench("pow(a, 2^m - 2)", 200, [&](int i){
        sink = sink ^ pow(A[i & MASK], EXP).d[0]; });

    printf("\ncycles = TSC (__rdtsc), counts at the nominal CPU frequency\n");
    printf("------------------------------\n\n");
}
