#include <string>
#include <vector>
#include <array>
#include <iostream>

using namespace std;
using ll = long long;

constexpr int MOD = 1000000007;
constexpr ll BIG = 2e18 + 10;

struct Alphs {
    array<ll, 26> count;
    Alphs() { count.fill(0); }
    Alphs &operator+=(const Alphs &other) {
        for (int i = 0; i < 26; ++i) {
            count[i] = (count[i] + other.count[i]) % MOD;
        }
        return *this;
    }
    Alphs &operator-=(const Alphs &other) {
        for (int i = 0; i < 26; ++i) {
            count[i] = (count[i] - other.count[i] + MOD) % MOD;
        }
        return *this;
    }
};

vector<ll> lengths;
vector<Alphs> accum_counts;
string s;

void generate_lengths_and_accum_counts() {
    ll len = s.size() / 2;
    lengths.push_back(len);
    accum_counts.emplace_back();
    for (int i = 0; i < len; ++i) {
        accum_counts.back().count[s[i] - 'a']++;
    }

    while (true) {
        len *= 2;
        lengths.push_back(len);
        if (len > BIG) break;
        accum_counts.emplace_back(accum_counts.back());
        accum_counts.back() += accum_counts.front();
    }
}

Alphs solve(ll pos, int idx) {
    if (idx == 0 || idx == 1) {
        Alphs result;
        for (ll i = 0; i < pos; ++i) {
            result.count[s[i] - 'a']++;
        }
        return result;
    }
    if (pos < lengths[idx - 1]) {
        return solve(pos, idx - 1);
    }
    Alphs result = accum_counts[idx - 1];
    result += solve(pos - lengths[idx - 1], idx - 2);
    return result;
}

int main() {
    ll l, r, n;
    cin >> s >> l >> r;
    n = s.size();

    generate_lengths_and_accum_counts();

    Alphs ans = solve(r, lengths.size());
    ans -= solve(l - 1, lengths.size());

    for (int i = 0; i < 26; ++i) {
        cout << ans.count[i] << " ";
    }
    return 0;
}
