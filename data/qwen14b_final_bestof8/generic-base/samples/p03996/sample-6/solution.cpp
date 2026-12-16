#include <iostream>
#include <vector>
#include <unordered_map>

int main() {
    int N, M;
    std::cin >> N >> M;
    int Q;
    std::cin >> Q;

    std::unordered_map<int, int> freq;
    for (int i = 0; i < Q; ++i) {
        int a;
        std::cin >> a;
        freq[a]++;
    }

    bool possible = true;
    for (const auto& [a, count] : freq) {
        if (count % N != 0) {
            possible = false;
            break;
        }
    }

    std::cout << (possible ? "Yes" : "No") << std::endl;
    return 0;
}
