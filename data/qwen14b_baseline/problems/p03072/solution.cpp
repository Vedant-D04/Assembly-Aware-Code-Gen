#include <iostream>
#include <vector>

int main() {
    int N;
    std::cin >> N;
    std::vector<int> heights(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> heights[i];
    }

    int count = 1; // The westmost mountain can always see the ocean
    for (int i = 1; i < N; ++i) {
        bool canSeeOcean = true;
        for (int j = 0; j < i; ++j) {
            if (heights[j] > heights[i]) {
                canSeeOcean = false;
                break;
            }
        }
        if (canSeeOcean) {
            ++count;
        }
    }

    std::cout << count << std::endl;
    return 0;
}
