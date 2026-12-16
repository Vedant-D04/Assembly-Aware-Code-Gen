#include <string>
#include <vector>
#include <iostream>
#include <array>

using namespace std;
typedef long long int llint;

constexpr int ALPH_SIZE = 26;
constexpr llint MOD = 1000000007;

class Alphs {
public:
    array<llint, ALPH_SIZE> count;
    Alphs() { count.fill(0); }
    Alphs& operator+=(const Alphs& other) {
        for (int i = 0; i < ALPH_SIZE; ++i) {
            count[i] = (count[i] + other.count[i]) % MOD;
        }
        return *this;
    }
    Alphs& operator-=(const Alphs& other) {
        for (int i = 0; i < ALPH_SIZE; ++i) {
            count[i] = (count[i] - other.count[i] + MOD) % MOD;
        }
        return *this;
    }
};

vector<llint> lengths;
vector<Alphs> sums;
string s;

void preprocess() {
    llint k = lengths.back();
    Alphs a = sums.back();
    while (true) {
        k += lengths[lengths.size() - 2];
        lengths.push_back(k);
        a += sums[sums.size() - 2];
        sums.push_back(a);
        if (lengths.back() > 1e18) break;
    }
}

Alphs query(llint x, llint fu) {
    Alphs result;
    if (fu == 0 || fu == 1) {
        for (llint i = 0; i < x; ++i) {
            result.count[s[i] - 'a']++;
        }
        return result;
    }
    if (x < lengths[fu - 1]) {
        return query(x, fu - 1);
    }
    result = sums[fu - 1];
    result += query(x - lengths[fu - 1], fu - 2);
    return result;
}

int main() {
    llint l, r, n;
    cin >> s;
    n = s.size();
    cin >> l >> r;

    Alphs initial;
    n /= 2;
    for (llint i = 0; i < n; ++i) {
        initial.count[s[i] - 'a']++;
    }
    sums.push_back(initial);
    lengths.push_back(n);

    for (llint j = 0; j < n; ++j) {
        s.pop_back();
    }

    llint mid = 0;
    llint left_hash = 0;
    llint right_hash = 0;
    const llint BASE = 101;
    llint base_power = 1;
    llint len = n;

    for (llint i = 1; i < n; ++i) {
        left_hash = (left_hash + (s[i - 1] - 'a') * base_power) % MOD;
        base_power = (base_power * BASE) % MOD;
        right_hash = (right_hash * BASE + (s[n - i] - 'a')) % MOD;
        if (left_hash == right_hash) {
            mid = i;
        }
    }

    for (llint j = 0; j < n - mid; ++j) {
        s.push_back(s[j]);
        initial.count[s[j] - 'a']++;
    }
    sums.push_back(initial);
    lengths.push_back(s.size());

    preprocess();

    auto result = query(r, lengths.size());
    result -= query(l - 1, lengths.size());

    for (int i = 0; i < ALPH_SIZE; ++i) {
        cout << result.count[i] << " ";
    }
    cout << endl;

    return 0;
}
