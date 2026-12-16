#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    std::vector<int> p(N);
    for(int i = 0; i < N; ++i) {
        std::cin >> p[i];
    }

    int operations = 0;

    for(int i = 0; i < N; ++i) {
        if(p[i] == i + 1) {
            continue;
        }
        for(int j = i + 1; j < N; ++j) {
            if(p[j] == i + 1) {
                std::swap(p[j], p[j - 1]);
                operations++;
            }
        }
    }

    std::cout << operations << std::endl;

    return 0;
}
