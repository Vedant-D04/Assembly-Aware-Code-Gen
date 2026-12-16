#include <iostream>
#include <string>
#include <vector>
#include <array>

using namespace std;
using ll = long long;

const int MOD = 1e9 + 7;
const ll BIG = 2e18 + 10;
const int ALPH_SIZE = 26;

struct Alphs {
    array<ll, ALPH_SIZE> count = {};
    Alphs() = default;
    Alphs& operator+=(const Alphs& other) {
        for (int i = 0; i < ALPH_SIZE; ++i) {
            count[i] += other.count[i];
        }
        return *this;
    }
    Alphs& operator-=(const Alphs& other) {
        for (int i = 0; i < ALPH_SIZE; ++i) {
            count[i] -= other.count[i];
        }
        return *this;
    }
};

vector<ll> lengths;
vector<Alphs> sums;
string s;

void generate_sums() {
    ll k = lengths.back();
    Alphs a = sums.back();
    while (true) {
        k += lengths[lengths.size() - 2];
        if (k > BIG) break;
        lengths.push_back(k);
        a += sums[sums.size() - 2];
        sums.push_back(a);
    }
}

Alphs solve(ll x, ll fu) {
    Alphs ans;
    if (fu == 0 || fu == 1) {
        for (ll i = 0; i < x; ++i) {
            ans.count[s[i] - 'a']++;
        }
        return ans;
    }
    if (x < lengths[fu - 1]) return solve(x, fu - 1);
    ans = sums[fu - 1];
    ans += solve(x - lengths[fu - 1], fu - 2);
    return ans;
}

int main() {
    ll l, r, n;
    cin >> s >> l >> r;
    n = s.size();
    Alphs initial;
    for (int i = 0; i < n / 2; ++i) {
        initial.count[s[i] - 'a']++;
    }
    sums.push_back(initial);
    lengths.push_back(n / 2);

    for (int j = 0; j < n / 2; ++j) {
        s.pop_back();
    }

    ll mid = n / 2;
    for (int i = 1; i < mid; ++i) {
        mid = i;
        break;
    }

    for (int j = 0; j < n - mid; ++j) {
        s.push_back(s[j]);
        initial.count[s[j] - 'a']++;
    }
    sums.push_back(initial);
    lengths.push_back(s.size());

    generate_sums();

    auto result = solve(r, lengths.size());
    result -= solve(l - 1, lengths.size());

    for (int i = 0; i < ALPH_SIZE; ++i) {
        cout << result.count[i] << " ";
    }
    return 0;
}
