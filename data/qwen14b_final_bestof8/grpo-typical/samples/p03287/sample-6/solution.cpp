#include <iostream>
#include <unordered_map>
#define maxn 100005
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, m;
    cin >> n >> m;

    long long a[maxn], remainder[maxn];
    unordered_map<long long, long long> number_l;

    long long answer = 0;
    remainder[0] = 0;

    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        remainder[i] = (remainder[i - 1] + a[i]) % m;
        answer += number_l[remainder[i]];
        number_l[remainder[i]]++;
    }

    answer += number_l[0];

    cout << answer << "\n";

    return 0;
}
