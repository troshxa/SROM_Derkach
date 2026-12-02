#include "gf173_NB.h"

struct LRow {
    int count;
    int cols[2];
};

static LRow L[M];

gfNB173Element zero(){
    gfNB173Element res ={};
    return res;
}

gfNB173Element one(){
    gfNB173Element res = {{~0ULL,~0ULL,TOP_MASK}};
    return res;
}

gfNB173Element operator+(const gfNB173Element& a, const gfNB173Element& b){
    gfNB173Element res ={};
    for(int i = 0; i <3;i++){
        res.d[i] = a.d[i]^b.d[i];
    }
    return res;
}

static void setBit(gfNB173Element& a, int i) {
    a.d[i / 64] |= 1ULL << (i % 64);
}

static int getBit(const gfNB173Element& a, int i) {
    return (a.d[i / 64] >> (i % 64)) & 1;
}

void initNB() {
    int pow2[M];
    pow2[0] = 1;
    for (int i = 1; i < M; i++)
        pow2[i] = pow2[i - 1] * 2 % P;

    for (int i = 0; i < M; i++) {
        L[i].count = 0;
        for (int j = 0; j < M; j++) {
            int a = pow2[i], b = pow2[j];
            if ((a + b) % P == 1 ||(a - b + P) % P == 1 ||(b - a + P) % P == 1 ||(2 * P - a - b) % P == 1){
                L[i].cols[L[i].count++] = j;
            }
        }
    }
}

gfNB173Element rotl1(const gfNB173Element& a) {
    gfNB173Element res;
    uint64_t b0 = a.d[0] & 1;                       
    res.d[0] = (a.d[0] >> 1) | (a.d[1] << 63);
    res.d[1] = (a.d[1] >> 1) | (a.d[2] << 63);
    res.d[2] = (a.d[2] >> 1) | (b0 << 44);           
    return res;
}

gfNB173Element rotr1(const gfNB173Element& a) {
    gfNB173Element res;
    uint64_t b172 = (a.d[2] >> 44) & 1;            
    res.d[2] = ((a.d[2] << 1) | (a.d[1] >> 63)) & TOP_MASK;
    res.d[1] = (a.d[1] << 1) | (a.d[0] >> 63);
    res.d[0] = (a.d[0] << 1) | b172;
    return res;
}


gfNB173Element operator*(const gfNB173Element& a, const gfNB173Element& b) {
    gfNB173Element res = zero();
    gfNB173Element u = a, v = b;

    for (int i = 0; i < M; i++) {
        int z = 0;
        for (int r = 0; r < M; r++) {
            if (getBit(u, r)) {
                for (int k = 0; k < L[r].count; k++)
                    z ^= getBit(v, L[r].cols[k]);
            }
        }
        if (z) setBit(res, i);
        u = rotl1(u);
        v = rotl1(v);
    }
    return res;
}

int trace(const gfNB173Element& a) {
    uint64_t x = a.d[0] ^ a.d[1] ^ a.d[2];
    x ^= x >> 32;
    x ^= x >> 16;
    x ^= x >> 8;
    x ^= x >> 4;
    x ^= x >> 2;
    x ^= x >> 1;
    return (int)(x & 1);
}

gfNB173Element square(const gfNB173Element& a) {
    return rotr1(a);
}

gfNB173Element pow(const gfNB173Element& a, const gfNB173Element& n){
    gfNB173Element res = one();

    for (int i = M - 1; i >= 0; i--){    
        res = square(res);
        if (getBit(n, i) == 1) {
            res = res * a;
        }
    }
    return res;
}


gfNB173Element inverse(const gfNB173Element& a) {
    const int n = M - 1;                   

    int top = 0;                           
    while ((n >> (top + 1)) != 0) top++;

    gfNB173Element b = a;                   
    int k = 1;

    for (int i = top - 1; i >= 0; i--) {
        gfNB173Element t = b;
        for (int j = 0; j < k; j++)         
            t = square(t);
        b = t * b;                          
        k *= 2;

        if ((n >> i) & 1) {
            b = square(b) * a;              
            k += 1;
        }
    }
    return square(b);
}

bool operator==(const gfNB173Element& a, const gfNB173Element& b) {
    for (int i = 0; i < 3; i++) {
        if (a.d[i] != b.d[i]) return false;
    }
    return true;
}

bool operator!=(const gfNB173Element& a, const gfNB173Element& b) {
    return !(a == b);
}

std::string toString(const gfNB173Element& a) {
    std::string s(M, '0');
    for (int i = 0; i < M; i++) {
        if (getBit(a, i)) s[i] = '1';
    }
    return s;
}

bool fromString(const std::string& s, gfNB173Element& a) {
    if ((int)s.size() != M) return false;
    a = zero();
    for (int i = 0; i < M; i++) {
        if (s[i] == '1') setBit(a, i);
        else if (s[i] != '0') return false;
    }
    return true;
}


bool expFromString(const std::string& s, gfNB173Element& n) {
    return fromString(std::string(s.rbegin(), s.rend()), n);
}