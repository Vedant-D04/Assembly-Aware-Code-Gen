#include <iostream>
#include <vector>

const int maxn = 100005;

int main() {
    long long n, m, answer = 0;
    std::cin >> n >> m;
    std::vector<long long> a(n + 1);
    std::vector<long long> remainder(n + 1);
    std::vector<long long> number_l(m + 1);

    for (int i = 1; i <= n; ++i) {
        std::cin >> a[i];
        remainder[i] = (remainder[i - 1] + a[i]) % m;
        answer += number_l[remainder[i]];
        number_l[remainder[i]]++;
    }
    answer += number_l[0];
    std::cout << answer << std::endl;
    return 0;
}
