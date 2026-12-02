#include "benchmarks.h"
#include "gf173.h"
#include <cstdio>
#include <chrono>
#include <random>
#include <string>
#include <intrin.h>

static std::mt19937_64 rng(20261202);

static gf173Element RandomElement(){
    gf173Element x = {{ rng(), rng(), rng() & ((1ULL << (M - 128)) - 1) }};
    return x;
}

const int POOL = 256;
const int MASK = POOL - 1;

static gf173Element A[POOL], B[POOL], E[POOL];   
static std::string  S[POOL];                    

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
    printf("--- Running Benchmarks: GF(2^%d), %d random elements ---\n", M, POOL);

    for (int i = 0; i < POOL; i++){
        A[i] = RandomElement();
        B[i] = RandomElement();
        E[i] = RandomElement();
        if (A[i] == zero()) A[i] = one();
        S[i] = ToString(A[i]);
    }

    Header("Field operations");
    Bench("zero()", 10000000, [&](int i){
        sink = sink ^ zero().d[i % 3]; });
    Bench("one()", 10000000, [&](int i){
        sink = sink ^ one().d[i % 3]; });
    Bench("a + b", 10000000, [&](int i){
        sink = sink ^ (A[i & MASK] + B[i & MASK]).d[0]; });
    Bench("a * b", 300000, [&](int i){
        sink = sink ^ (A[i & MASK] * B[i & MASK]).d[0]; });
    Bench("Square(a)", 1000000, [&](int i){
        sink = sink ^ Square(A[i & MASK]).d[0]; });
    Bench("Trace(a)", 5000, [&](int i){
        sink = sink ^ (uint64_t)Trace(A[i & MASK]); });
    Bench("Pow(a, e), 173-bit e", 3000, [&](int i){
        sink = sink ^ Pow(A[i & MASK], E[i & MASK]).d[0]; });
    Bench("Inverse(a)", 3000, [&](int i){
        sink = sink ^ Inverse(A[i & MASK]).d[0]; });
    Bench("ToString(a)", 300000, [&](int i){
        sink = sink ^ (uint64_t)ToString(A[i & MASK])[i % M]; });
    Bench("FromString(s)", 300000, [&](int i){
        gf173Element x; FromString(S[i & MASK], x); sink = sink ^ x.d[0]; });

    Header("Squaring vs multiplication");
    Bench("a * a", 300000, [&](int i){
        sink = sink ^ (A[i & MASK] * A[i & MASK]).d[0]; });
    Bench("Square(a)", 1000000, [&](int i){
        sink = sink ^ Square(A[i & MASK]).d[0]; });

    printf("\ncycles = TSC (__rdtsc), counts at the nominal CPU frequency\n");
    printf("------------------------------\n\n");
}
