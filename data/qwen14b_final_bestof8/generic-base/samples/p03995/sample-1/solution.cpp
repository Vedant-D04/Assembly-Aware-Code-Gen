#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long R, C;
    cin >> R >> C;

    long long N;
    cin >> N;

    vector<long long> a(R * C, -1);
    for(long long i = 0; i < N; ++i) {
        long long r, c, val;
        cin >> r >> c >> val;
        a[(r-1)*C + (c-1)] = val;
    }

    vector<long long> x(R + C, 0);
    vector<long long> y(R + C, 0);
    bool ok = true;

    for(long long i = 0; i < R; ++i) {
        for(long long j = 0; j < C; ++j) {
            if(a[i*C + j] == -1) continue;
            if((i + j) % 2 == 0) {
                if(x[i] != -1 && x[i] != a[i*C + j]) ok = false;
                else x[i] = a[i*C + j];
                if(y[j] != -1 && y[j] != a[i*C + j]) ok = false;
                else y[j] = a[i*C + j];
            } else {
                if(x[i] != -1 && x[i] != a[i*C + j]) ok = false;
                else x[i] = a[i*C + j];
                if(y[j] != -1 && y[j] != a[i*C + j]) ok = false;
                else y[j] = a[i*C + j];
            }
        }
    }

    for(long long i = 0; i < R; ++i) {
        for(long long j = 0; j < C; ++j) {
            if(a[i*C + j] == -1) {
                long long expected = (i + j) % 2 == 0 ? x[i] : y[j];
                if(expected == -1) {
                    ok = false;
                    break;
                }
                a[i*C + j] = expected;
            }
        }
    }

    if(!ok) {
        cout << "No\n";
        return 0;
    }

    for(long long i = 0; i < R - 1; ++i) {
        for(long long j = 0; j < C - 1; ++j) {
            if(a[i*C + j] + a[(i+1)*C + j+1] != a[i*C + j+1] + a[(i+1)*C + j]) {
                cout << "No\n";
                return 0;
            }
        }
    }

    cout << "Yes\n";
    return 0;
}
