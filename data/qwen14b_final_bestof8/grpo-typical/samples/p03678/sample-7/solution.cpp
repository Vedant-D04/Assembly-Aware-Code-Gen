#include <string>
#include <vector>
#include <array>
#include <iostream>

using namespace std;
typedef long long int llint;

class alphs {
public:
    array<llint, 26> kaz;
    alphs() { for (int i = 0; i < 26; ++i) kaz[i] = 0; }
    alphs& operator+=(const alphs& other) {
        for (int i = 0; i < 26; ++i) kaz[i] += other.kaz[i];
        return *this;
    }
    alphs& operator-=(const alphs& other) {
        for (int i = 0; i < 26; ++i) kaz[i] -= other.kaz[i];
        return *this;
    }
};

vector<llint> retu;
vector<alphs> mowa;
string str;

void retus() {
    llint k = retu.back();
    alphs a = mowa.back();
    while (true) {
        k += retu[retu.size() - 2];
        retu.push_back(k);
        a += mowa[mowa.size() - 2];
        mowa.push_back(a);
        if (k > 2e18) break;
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
        ueha %= 1000000007;
        uegen *= ueka;
        uegen %= 1000000007;
        siha *= ueka;
        siha += (str[n - i] - 'a');
        siha %= 1000000007;
        if (ueha == siha) iti = i;
    }
    for (llint j = 0; j < n - iti; ++j) {
        str.push_back(str[j]);
        it.kaz[str[j] - 'a']++;
    }
    mowa.push_back(it);
    retu.push_back(str.size());
    retus();
    auto ans = solve(r, retu.size());
    ans -= solve(l - 1, retu.size());
    for (llint i = 0; i < 26; ++i) cout << ans.kaz[i] << " ";
    return 0;
}
