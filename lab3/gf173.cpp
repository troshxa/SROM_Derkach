#include "gf173.h"

gf173Element zero(){
    gf173Element res ={};
    return res;
}
gf173Element one(){
    gf173Element res = {{1ULL}};
    return res;
}

gf173Element operator+(const gf173Element& a, const gf173Element& b){
    gf173Element res ={};
    for(int i = 0; i <3;i++){
        res.d[i] = a.d[i]^b.d[i];
    }
    return res;
}

static int GetBit(const gf173Element& t, int k){
    return (t.d[k / 64] >> (k % 64)) & 1;
}

static void XorShifted(gf173Wide& t, uint64_t T, int s){
    int w = s / 64;
    int b = s % 64;
    t.d[w] ^= T << b;
    if (b != 0)
        t.d[w + 1] ^= T >> (64 - b);
}

gf173Element Reduce(gf173Wide t){
    for (int i = 5; i >= 3; i--){
        uint64_t T = t.d[i];
        if (T == 0) continue;
        t.d[i] = 0;
        int base = 64 * i - M;                  
        for (int j = 0; j < 4; j++)
            XorShifted(t, T, base + tail[j]);
    }

    uint64_t T = t.d[2] >> 45;
    t.d[2] &= (1ULL << 45) - 1;
    for (int j = 0; j < 4; j++)
        XorShifted(t, T, tail[j]);

    gf173Element res = {{ t.d[0], t.d[1], t.d[2] }};
    return res;
}

gf173Element operator*(const gf173Element& a, const gf173Element& b){
    gf173Wide res = {};
    for(int i=0;i<M;i++){
        if(GetBit(b,i)==1){
            for(int j = 0; j<3;j++){
                XorShifted(res, a.d[j],i+j*64);
            }
        }
    }
    return Reduce(res);
}

gf173Element Square(const gf173Element& a){
    gf173Wide w = {};
    for (int j = 0; j < 3; j++){
        for (int k = 0; k < 32; k++){
            uint64_t lo = (a.d[j] >> k) & 1;          
            uint64_t hi = (a.d[j] >> (k + 32)) & 1;  
            w.d[2 * j]     |= lo << (2 * k);
            w.d[2 * j + 1] |= hi << (2 * k);
        }
    }
    return Reduce(w);
}

int Trace(const gf173Element& a){
    gf173Element t   = a;       
    gf173Element sum = a;       
    for (int i = 1; i < M; i++){ 
        t   = Square(t);
        sum = sum + t;
    }
    return (int)sum.d[0];  
}

gf173Element Pow(const gf173Element& a, const gf173Element& n){
    gf173Element res = one();

    for (int i = M - 1; i >= 0; i--){    
        res = Square(res);
        if (GetBit(n, i) == 1) {
            res = res * a;
        }
    }
    return res;
}

gf173Element Inverse(const gf173Element& a){
    gf173Element res = a;            

    for (int i = M - 2; i >= 1; i--){ 
        res = Square(res);
        res = res * a;
    }

    return Square(res);           
}

bool operator==(const gf173Element& a, const gf173Element& b){
    for (int i = 0; i < 3; i++){
        if (a.d[i] != b.d[i])
            return false;
    }
    return true;
}

bool operator!=(const gf173Element& a, const gf173Element& b){
    return !(a == b);
}


std::string ToString(const gf173Element& a){
    std::string s(M, '0');
    for (int i = 0; i < M; i++){
        if (GetBit(a, i) == 1)
            s[M - 1 - i] = '1';     
    }
    return s;
}


bool FromString(const std::string& s, gf173Element& a){
    int n = (int)s.size();
    if (n == 0 || n > M) return false;

    gf173Element res = {};
    for (int k = 0; k < n; k++){
        char ch = s[n - 1 - k];    
        if (ch == '1')
            res.d[k / 64] |= 1ULL << (k % 64);
        else if (ch != '0')
            return false;
    }
    a = res;
    return true;
}