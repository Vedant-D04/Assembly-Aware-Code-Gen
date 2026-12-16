#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1e9 + 5;

int main() {
    int n;
    cin >> n;
    vector<int> A(n), B(n), C(n);
    for (int &x : A) cin >> x;
    for (int &x : B) cin >> x;
    for (int &x : C) cin >> x;

    vector<int> countA(MAXN, 0), countB(MAXN, 0), countC(MAXN, 0);
    for (int x : A) countA[x]++;
    for (int x : B) countB[x]++;
    for (int x : C) countC[x]++;

    vector<long long> prefixSumC(MAXN, 0);
    for (int i = 1; i < MAXN; ++i) {
        prefixSumC[i] = prefixSumC[i - 1] + countC[i];
    }

    long long ret = 0;
    for (int i = 1; i < MAXN; ++i) {
        if (!countB[i]) continue;
        for (int j = 1; j < i; ++j) {
            if (!countA[j]) continue;
            ret += countA[j] * countB[i] * prefixSumC[i - 1];
        }
    }

    cout << ret << '\n';
    return 0;
}
