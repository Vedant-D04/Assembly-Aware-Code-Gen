#include<string>
#include<vector>
#include<algorithm>
#include<iostream>
#include<array>
using namespace std;
typedef long long int llint;

constexpr int MOD = 1000000007;
constexpr llint BIG = 2e18 + 10;
constexpr int ALPH_SIZE = 26;

struct AlphaCount {
    array<llint, ALPH_SIZE> counts;
    AlphaCount() { counts.fill(0); }
    AlphaCount& operator+=(const AlphaCount& other) {
        for(int i = 0; i < ALPH_SIZE; ++i) {
            counts[i] += other.counts[i];
            if(counts[i] >= MOD) counts[i] -= MOD;
        }
        return *this;
    }
    AlphaCount& operator-=(const AlphaCount& other) {
        for(int i = 0; i < ALPH_SIZE; ++i) {
            counts[i] -= other.counts[i];
            if(counts[i] < 0) counts[i] += MOD;
        }
        return *this;
    }
};

vector<llint> retu;
vector<AlphaCount> mowa;
string str;
int n;

void precompute() {
    n = str.size() / 2;
    AlphaCount initial;
    for(int i = 0; i < n; ++i) {
        initial.counts[str[i] - 'a']++;
    }
    mowa.push_back(initial);
    retu.push_back(n);

    string doubled = str.substr(n);
    for(int i = 0; i < n; ++i) {
        doubled += str[i];
    }
    str = doubled;

    AlphaCount current = initial;
    llint length = n;
    while(true) {
        length *= 2;
        current += current;
        if(length > BIG) break;
        retu.push_back(length);
        mowa.push_back(current);
    }
}

AlphaCount solve(llint x, llint fu) {
    AlphaCount result;
    if(fu == 0 || fu == 1) {
        for(llint i = 0; i < x; ++i) {
            result.counts[str[i] - 'a']++;
        }
        return result;
    }
    if(x < retu[fu - 1]) {
        return solve(x, fu - 1);
    }
    result = mowa[fu - 1];
    result += solve(x - retu[fu - 1], fu - 2);
    return result;
}

int main() {
    cin >> str;
    llint l, r;
    cin >> l >> r;
    
    precompute();
    
    auto ans = solve(r, retu.size());
    ans -= solve(l - 1, retu.size());

    for(int i = 0; i < ALPH_SIZE; ++i) {
        cout << ans.counts[i] << " ";
    }
    return 0;
}
