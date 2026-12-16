#include <iostream>
#include <string>
#include <vector>
#include <array>

using namespace std;
typedef long long int llint;

constexpr int MOD = 1000000007;
constexpr llint BIG = 2e18 + 10;
constexpr int ALPHABET_SIZE = 26;

struct Alphs {
    array<llint, ALPHABET_SIZE> kaz = {};

    Alphs& operator+=(const Alphs& other) {
        for (int i = 0; i < ALPHABET_SIZE; ++i) {
            kaz[i] += other.kaz[i];
        }
        return *this;
    }

    Alphs& operator-=(const Alphs& other) {
        for (int i = 0; i < ALPHABET_SIZE; ++i) {
            kaz[i] -= other.kaz[i];
        }
        return *this;
    }
};

vector<llint> retu;
vector<Alphs> mowa;
string str;

void retus() {
    llint k = retu.back();
    Alphs a = mowa.back();
    while (true) {
        k += retu[retu.size() - 2];
        retu.push_back(k);
        a += mowa[mowa.size() - 2];
        mowa.push_back(a);
        if (retu.back() > BIG) {
            return;
        }
    }
}

Alphs solve(llint x, llint fu) {
    Alphs ans;
    if (fu == 0 || fu == 1) {
        for (llint i = 0; i < x; ++i) {
            ans.kaz[str[i] - 'a']++;
        }
        return ans;
    }
    if (x < retu[fu - 1]) {
        return solve(x, fu - 1);
    }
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
    for (int i = 0; i < n; ++i) {
        it.kaz[str[i] - 'a']++;
    }
    mowa.push_back(it);
    retu.push_back(n);
    for (int j = 0; j < n; ++j) {
        str.pop_back();
    }
    llint ueha = 0;
    llint siha = 0;
    const llint ueka = 101;
    llint uegen = 1;
    llint iti = n;
    for (int i = 1; i < n; ++i) {
        ueha += (str[i - 1] - 'a') * uegen;
        ueha %= MOD;
        uegen *= ueka;
        uegen %= MOD;
        siha *= ueka;
        siha += (str[n - i] - 'a');
        siha %= MOD;
        if (ueha == siha) {
            iti = i;
        }
    }
    for (int j = 0; j < n - iti; ++j) {
        str.push_back(str[j]);
        it.kaz[str[j] - 'a']++;
    }
    mowa.push_back(it);
    retu.push_back(str.size());
    retus();
    auto ans = solve(r, retu.size());
    ans -= solve(l - 1, retu.size());
    for (int i = 0; i < ALPHABET_SIZE; ++i) {
        cout << ans.kaz[i] << " ";
    }
    return 0;
}
