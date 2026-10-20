#include <iostream>
#include <unordered_set>

int main() {
    int N;
    std::cin >> N;

    std::unordered_set<int> seen;
    bool isDistinct = true;

    for (int i = 0; i < N; ++i) {
        int A;
        std::cin >> A;
        if (seen.find(A) != seen.end()) {
            isDistinct = false;
            break;
        }
        seen.insert(A);
    }

    if (isDistinct) {
        std::cout << "YES" << std::endl;
    } else {
        std::cout << "NO" << std::endl;
    }

    return 0;
}
