#include<iostream>
#include<algorithm>
using namespace std;

const int MAXN = 200005;
long long L, n, A[MAXN], S[MAXN];

void compute(long long *arr) {
    for (int i = 1; i <= n; ++i) {
        S[i] = S[i - 1] + arr[i];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin >> L >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> A[i];
    }

    compute(A);

    long long rez = 0;
    for (int i = 1; i <= n; ++i) {
        long long st = max(0, i - 1 - (n - i));
        long long dr = min(n - i, i - 1);
        long long dist = 2 * (S[i - 1] - S[max(0, i - st - 1)]) + 2 * ((n - i) * L - (S[min(n, i + dr)] - S[i])) + L - A[i];
        rez = max(rez, dist);
    }

    for (int i = 1; i <= n; ++i) {
        A[i] = L - A[i];
    }
    reverse(A + 1, A + n + 1);

    compute(A);

    for (int i = 1; i <= n; ++i) {
        long long st = max(0, i - 1 - (n - i));
        long long dr = min(n - i, i - 1);
        long long dist = 2 * (S[i - 1] - S[max(0, i - st - 1)]) + 2 * ((n - i) * L - (S[min(n, i + dr)] - S[i])) + L - A[i];
        rez = max(rez, dist);
    }

    cout << rez << "\n";

    return 0;
}
