#include <iostream>
#include <cstdio>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N;
    std::cin >> N;
    char S[N + 1];
    std::scanf("%s", S);

    int count = 0;
    for (int i = 0; i <= N - 3; ++i) {
        if (S[i] == 'A' && S[i + 1] == 'B' && S[i + 2] == 'C') {
            ++count;
        }
    }

    std::cout << count << '\n';
    return 0;
}
