#include <string>
#include <vector>
#include <iostream>
#include <array>
#include <immintrin.h>

using namespace std;

typedef long long int llint;

const int mod = 1000000007;
const llint big = 2e18 + 10;

struct alphs {
    __m256i kaz;
    alphs() : kaz(_mm256_setzero_si256()) {}
    alphs& operator+=(const alphs& other) {
        kaz = _mm256_add_epi64(kaz, other.kaz);
        return *this;
    }
    alphs& operator-=(const alphs& other) {
        kaz = _mm256_sub_epi64(kaz, other.kaz);
        return *this;
    }
};

vector<llint> retu;
vector<alphs> mowa;
string str;

void retus(void) {
    llint k = retu.back();
    alphs a = mowa.back();
    while (true) {
        k += retu[retu.size() - 2];
        retu.push_back(k);
        a += mowa[mowa.size() - 2];
        mowa.push_back(a);
        if (retu.back() > big) return;
    }
}

alphs solve(llint x, llint fu) {
    alphs ans;
    if (fu == 0 || fu == 1) {
        for (llint i = 0; i < x; ++i) {
            ans.kaz = _mm256_add_epi64(ans.kaz, _mm256_set_epi64x(0, 0, 0, 0, 0, 0, 0, i >= str.size() ? 0 : (str[i] == 'a' ? 1 : 0)));
        }
        return ans;
    }
    if (x < retu[fu - 1]) return solve(x, fu - 1);
    ans = mowa[fu - 1];
    ans += solve(x - retu[fu - 1], fu - 2);
    return ans;
}

int main(void) {
    llint l, r, n;
    cin >> str;
    n = str.size();
    cin >> l >> r;
    alphs it;
    n /= 2;
    for (llint i = 0; i < n; ++i) {
        it.kaz = _mm256_add_epi64(it.kaz, _mm256_set_epi64x(0, 0, 0, 0, 0, 0, 0, str[i] == 'a' ? 1 : 0));
    }
    mowa.push_back(it);
    retu.push_back(n);
    for (llint j = 0; j < n; ++j) str.pop_back();
    llint ueha = 0;
    llint siha = 0;
    const llint ueka = 101;
    llint uegen = 1;
    llint iti = n;
    for (llint i = 1; i < n; ++i) {
        ueha += (str[i - 1] - 'a') * uegen;
        ueha %= mod;
        uegen *= ueka;
        uegen %= mod;
        siha *= ueka;
        siha += (str[n - i] - 'a');
        siha %= mod;
        if (ueha == siha) iti = i;
    }
    for (llint j = 0; j < n - iti; ++j) {
        str.push_back(str[j]);
        it.kaz = _mm256_add_epi64(it.kaz, _mm256_set_epi64x(0, 0, 0, 0, 0, 0, 0, str[j] == 'a' ? 1 : 0));
    }
    mowa.push_back(it);
    retu.push_back(str.size());
    retus();
    auto ans = solve(r, retu.size());
    ans -= solve(l - 1, retu.size());
    __m256i mask = _mm256_set_epi64x(0, 0, 0, 0, 0, 0, 0, 1);
    for (llint i = 0; i < 26; ++i) {
        cout << ((unsigned long long)_mm256_extract_epi64(ans.kaz, i) & 0xFFFFFFFFFFFFFF) << " ";
    }
    return 0;
}
