#include <string>
#include <array>
#include <iostream>

using namespace std;
typedef long long int llint;

const int mod = 1000000007;
const llint big = 2e18 + 10;

class alphs {
public:
    array<llint, 26> kaz;
    alphs() { kaz.fill(0); }
    alphs& operator+=(const alphs& other) {
        for (int i = 0; i < 26; ++i) kaz[i] += other.kaz[i];
        return *this;
    }
    alphs& operator-=(const alphs& other) {
        for (int i = 0; i < 26; ++i) kaz[i] -= other.kaz[i];
        return *this;
    }
};

array<llint, 101> retu;
array<alphs, 101> mowa;
string str;

void retus() {
    llint k = retu.back();
    alphs a = mowa.back();
    while (true) {
        k += retu[retu.size() - 2];
        retu[kazu++] = k;
        a += mowa[kazu - 2];
        mowa[kazu++] = a;
        if (retu[kazu - 1] > big) break;
    }
}

alphs solve(llint x, llint fu) {
    alphs ans;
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
    alphs it;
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
        siha += (str[n - i] - 'a');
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
    auto ans = solve(r, kazu);
    ans -= solve(l - 1, kazu);
    for (llint i = 0; i < 26; ++i) cout << ans.kaz[i] << " ";
    return 0;
}
