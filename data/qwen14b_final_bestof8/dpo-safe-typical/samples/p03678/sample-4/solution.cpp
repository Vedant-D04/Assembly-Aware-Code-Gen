#include <string>
#include <vector>
#include <iostream>
#include <immintrin.h>

using namespace std;

typedef long long ll;

const int MOD = 1e9 + 7;
const ll BIG = 2e18 + 10;

struct Alphs {
    __m256i data[2];

    Alphs() {
        data[0] = _mm256_setzero_si256();
        data[1] = _mm256_setzero_si256();
    }

    Alphs &operator+=(const Alphs &other) {
        data[0] = _mm256_add_epi64(data[0], other.data[0]);
        data[1] = _mm256_add_epi64(data[1], other.data[1]);
        return *this;
    }

    Alphs &operator-=(const Alphs &other) {
        data[0] = _mm256_sub_epi64(data[0], other.data[0]);
        data[1] = _mm256_sub_epi64(data[1], other.data[1]);
        return *this;
    }
};

vector<ll> retu;
vector<Alphs> mowa;
string str;

void retus() {
    ll k = retu.back();
    Alphs a = mowa.back();
    while (true) {
        k += retu[retu.size() - 2];
        retu.push_back(k);
        a += mowa[mowa.size() - 2];
        mowa.push_back(a);
        if (retu.back() > BIG) return;
    }
}

Alphs solve(ll x, ll fu) {
    Alphs ans;
    if (fu == 0 || fu == 1) {
        for (ll i = 0; i < x; i++) {
            int idx = str[i] - 'a';
            if (idx < 16) {
                __m256i mask = _mm256_set1_epi64x(1LL << idx);
                ans.data[0] = _mm256_add_epi64(ans.data[0], mask);
            } else {
                __m256i mask = _mm256_set1_epi64x(1LL << (idx - 16));
                ans.data[1] = _mm256_add_epi64(ans.data[1], mask);
            }
        }
        return ans;
    }
    if (x < retu[fu - 1]) return solve(x, fu - 1);
    ans = mowa[fu - 1];
    ans += solve(x - retu[fu - 1], fu - 2);
    return ans;
}

int main() {
    ll l, r, n;
    cin >> str >> l >> r;
    n = str.size();
    Alphs it;
    for (ll i = 0; i < n; i++) {
        int idx = str[i] - 'a';
        if (idx < 16) {
            __m256i mask = _mm256_set1_epi64x(1LL << idx);
            it.data[0] = _mm256_add_epi64(it.data[0], mask);
        } else {
            __m256i mask = _mm256_set1_epi64x(1LL << (idx - 16));
            it.data[1] = _mm256_add_epi64(it.data[1], mask);
        }
    }
    mowa.push_back(it);
    retu.push_back(n);

    ll half = n / 2;
    for (ll j = 0; j < half; j++) str.pop_back();

    ll ha = 0, sa = 0;
    const ll ka = 101;
    ll ge = 1;
    ll iti = half;

    for (ll i = 1; i < half; i++) {
        ha += (str[i - 1] - 'a') * ge;
        ha %= MOD;
        ge *= ka;
        ge %= MOD;
        sa *= ka;
        sa += str[half - i] - 'a';
        sa %= MOD;
        if (ha == sa) iti = i;
    }

    for (ll j = 0; j < half - iti; j++) {
        str.push_back(str[j]);
        int idx = str[j] - 'a';
        if (idx < 16) {
            __m256i mask = _mm256_set1_epi64x(1LL << idx);
            it.data[0] = _mm256_add_epi64(it.data[0], mask);
        } else {
            __m256i mask = _mm256_set1_epi64x(1LL << (idx - 16));
            it.data[1] = _mm256_add_epi64(it.data[1], mask);
        }
    }
    mowa.push_back(it);
    retu.push_back(str.size());

    retus();
    auto ans = solve(r, retu.size());
    ans -= solve(l - 1, retu.size());

    for (ll i = 0; i < 26; i++) {
        int cnt = 0;
        if (i < 16) {
            cnt = __builtin_popcountll(_mm256_extract_epi64(ans.data[0], i));
        } else {
            cnt = __builtin_popcountll(_mm256_extract_epi64(ans.data[1], i - 16));
        }
        cout << cnt << " ";
    }
    return 0;
}
