#include <bits/stdc++.h>
using namespace std;

int main() {
    long long N, R;
    cin >> N >> R;

    if (N < 10) {
        R += 100 * (10 - N);
    }
    cout << R << '\n';
}
