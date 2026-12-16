#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Node {
    ll cnt[26];
    Node() { memset(cnt, 0, sizeof(cnt)); }
    void add(int c) { cnt[c - 'a']++; }
    Node operator+(const Node& other) const {
        Node res = *this;
        for (int i = 0; i < 26; ++i) res.cnt[i] += other.cnt[i];
        return res;
    }
};

Node get_f(const string& s) {
    int n = s.size();
    Node ret;
    for (int i = 0; i < n; ++i) ret.add(s[i]);
    for (int i = 0; i < n; ++i) ret.add(s[i]);
    return ret;
}

Node power(Node base, ll exp, const Node& identity) {
    Node result = identity;
    while (exp > 0) {
        if (exp % 2 == 1) result = result + base;
        base = base + base;
        exp /= 2;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    ll l, r;
    cin >> s >> l >> r;

    int n = s.size();
    assert(n >= 2 && n <= 200000);
    assert(l >= 1 && r <= 1e18);
    assert(n % 2 == 0);

    Node identity;
    for (int i = 0; i < 26; ++i) identity.add('a' + i);

    Node fs = get_f(s);
    Node fs2 = power(fs, 2, identity);

    ll period = n * 2;
    ll start = (l - 1) % period;
    ll end = (r - 1) % period;

    Node result;
    if (start <= end) {
        for (ll i = start; i <= end; ++i) {
            result.add(s[i % n]);
        }
    } else {
        for (ll i = start; i < period; ++i) {
            result.add(s[i % n]);
        }
        for (ll i = 0; i <= end; ++i) {
            result.add(s[i % n]);
        }
    }

    for (int i = 0; i < 26; ++i) cout << result.cnt[i] << (i == 25 ? '\n' : ' ');

    return 0;
}
