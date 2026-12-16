#include <iostream>
#include <string>
using namespace std;

typedef long long ll;

const ll MOD = 1e9 + 7;

ll modPow(ll base, ll exp) {
    ll result = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1) result = (result * base) % MOD;
        base = (base * base) % MOD;
        exp >>= 1;
    }
    return result;
}

int main() {
    int N;
    string S;
    cin >> N >> S;

    ll blackCount = 0;
    for (char c : S) {
        if (c == 'B') blackCount++;
    }

    if (blackCount % 2 != 0) {
        cout << 0 << endl;
        return 0;
    }

    ll halfBlackCount = blackCount / 2;
    ll ways = modPow(2, halfBlackCount);

    cout << ways << endl;
    return 0;
}
