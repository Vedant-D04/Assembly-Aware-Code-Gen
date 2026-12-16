#include <iostream>
#include <string>
#include <vector>
#include <array>

using namespace std;
typedef long long ll;

const int MOD = 1000000007;
const ll BIG = 2e18 + 10;

struct Alphs {
    array<ll, 26> count;
    Alphs() { count.fill(0); }
    void add(const Alphs &other) {
        for (int i = 0; i < 26; ++i) count[i] += other.count[i];
    }
};

vector<ll> lengths;
vector<Alphs> results;
string s;

void precompute() {
    ll len = s.size() / 2;
    Alphs init;
    for (int i = 0; i < len; ++i) init.count[s[i] - 'a']++;
    results.push_back(init);
    lengths.push_back(len);

    while (true) {
        len += lengths[lengths.size() - 2];
        if (len > BIG) break;
        results.emplace_back(results.back());
        results.back().add(results[lengths.size() - 2]);
        lengths.push_back(len);
    }
}

Alphs compute(ll pos, int depth) {
    if (depth == 0 || depth == 1) {
        Alphs result;
        for (ll i = 0; i < pos; ++i) result.count[s[i] - 'a']++;
        return result;
    }
    if (pos < lengths[depth - 1]) return compute(pos, depth - 1);
    Alphs result = results[depth - 1];
    result.add(compute(pos - lengths[depth - 1], depth - 2));
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> s;
    ll l, r;
    cin >> l >> r;

    precompute();

    Alphs right = compute(r, lengths.size());
    Alphs left = compute(l - 1, lengths.size());

    Alphs result = right;
    result.add(left);

    for (int i = 0; i < 26; ++i) cout << result.count[i] << (i == 25 ? '\n' : ' ');

    return 0;
}
