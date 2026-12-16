#include <iostream>
#include <vector>

const int maxn = 100005;
const int MOD = 1000000007; // Assuming a large enough mod for overflow safety

inline int addMod(int a, int b) {
    return ((long long)a + b) % MOD;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long n, m;
    std::cin >> n >> m;

    std::vector<long long> a(n + 1);
    std::vector<long long> remainder(n + 1);
    std::vector<long long> number_l(m, 0);

    for (int i = 1; i <= n; ++i) {
        std::cin >> a[i];
        remainder[i] = addMod(remainder[i - 1], a[i]);
        
        if (remainder[i] >= m) {
            remainder[i] -= m;
        }

        number_l[remainder[i]]++;
    }

    long long answer = number_l[0];
    for (int i = 1; i <= n; ++i) {
        answer += number_l[remainder[i]];
    }

    std::cout << answer << '\n';

    return 0;
}
