#include <iostream>
#include <vector>
using namespace std;

const int maxn = 100005;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, m;
    cin >> n >> m;
    vector<long long> a(n + 1), remainder(n + 1), number_l(m, 0);
    long long answer = 0;

    for(int i = 1; i <= n; ++i) {
        cin >> a[i];
        remainder[i] = (remainder[i - 1] + a[i]) % m;
        answer += number_l[remainder[i]];
        ++number_l[remainder[i]];
    }
    answer += number_l[0]; // Include cases where the subarray starts from index 0
    cout << answer << '\n';

    return 0;
}
