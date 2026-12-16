#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N;
    std::cin >> N;

    std::vector<std::array<int, 3>> sides(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> sides[i][0] >> sides[i][1] >> sides[i][2];
        std::sort(sides[i].begin(), sides[i].end());
    }

    for (const auto& s : sides) {
        if (s[0] + s[1] > s[2] && s[0] * s[0] + s[1] * s[1] == s[2] * s[2]) {
            std::cout << "YES\n";
        } else {
            std::cout << "NO\n";
        }
    }

    return 0;
}
