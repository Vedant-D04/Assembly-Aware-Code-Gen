#include <string>
#include <array>
#include <iostream>

using namespace std;
typedef long long int llint;

const int mod = 1000000007;
const llint big = 2e18 + 10;

struct Alphs {
    array<llint, 26> kaz;
    Alphs() { kaz.fill(0); }
    Alphs& operator+=(const Alphs& other) {
        for (int i = 0; i < 26; ++i) kaz[i] += other.kaz[i];
        return *this;
    }
    Alphs& operator-=(const Alphs& other) {
        for (int i = 0; i < 26; ++i) kaz[i] -= other.kaz[i];
        return *this;
    }
};

array<llint, 200> retu;
array<Alphs, 200> mowa;
string str;

void retus() {
    llint k = retu.back();
    Alphs a = mowa.back();
    while (true) {
        k += retu[retu.size() - 2];
        retu[k / 2] = k;
        a += mowa[mowa.size() - 2];
        mowa[k / 2] = a;
        if (k > big) break;
    }
}

Alphs solve(llint x, llint fu) {
    Alphs ans;
    if (fu == 0 || fu == 1) {
        for (llint i = 0; i < x; ++i) ans.kaz[str[i] - 'a']++;
        return ans;
    }
    if (x < retu[fu - 1]) return solve(x, fu - 1);
    ans = mowa[fu - 1];
    ans += solve(x - retu[fu - 1], fu - 2);
    return ans;
}

int main() {
    llint l, r, n;
    cin >> str;
    n = str.size();
    cin >> l >> r;
    Alphs it;
    n /= 2;
    for (llint i = 0; i < n; ++i) it.kaz[str[i] - 'a']++;
    mowa[0] = it;
    retu[0] = n;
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
        siha += str[n - i] - 'a';
        siha %= mod;
        if (ueha == siha) iti = i;
    }
    for (llint j = 0; j < n - iti; ++j) {
        str.push_back(str[j]);
        it.kaz[str[j] - 'a']++;
    }
    mowa[1] = it;
    retu[1] = str.size();
    retus();
    auto ans = solve(r, retu.size());
    ans -= solve(l - 1, retu.size());
    for (int i = 0; i < 26; ++i) cout << ans.kaz[i] << " ";
    return 0;
}
