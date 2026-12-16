#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    string M;
    while (cin >> N >> M && !(N == 0 && M == "0")) {
        long long m = 0;
        for (char c : M) {
            if (isdigit(c)) {
                m = m * N + (c - '0');
            } else {
                m = m * N + (toupper(c) - 'A' + 10);
            }
        }

        int count = 0;
        for (long long i = N; m / i >= 1; i *= N) {
            count += m / i;
        }
        cout << count << endl;
    }
    return 0;
}
