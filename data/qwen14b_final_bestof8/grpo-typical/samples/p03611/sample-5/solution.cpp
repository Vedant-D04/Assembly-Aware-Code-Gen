#include <bits/stdc++.h>
using namespace std;
const int MAX_VAL = 100000;

int main() {
    int N;
    cin >> N;
    vector<int> vec(N);
    vector<int> count(MAX_VAL + 2);

    for (int i = 0; i < N; ++i) {
        cin >> vec[i];
        count[vec[i]]++;
    }

    int ans = count[0] + count[1];
    for (int i = 1; i <= MAX_VAL; ++i) {
        int cnt = count[i - 1] + count[i] + count[i + 1];
        if (ans < cnt) {
            ans = cnt;
        }
    }

    cout << ans << '\n';
    return 0;
}
