#include <iostream>
#include <string>
#include <unordered_set>

int main() {
    int N;
    std::cin >> N;
    std::string S;
    std::cin >> S;

    int max_common_letters = 0;

    for (int i = 1; i < N; ++i) {
        std::unordered_set<char> set1(S.begin(), S.begin() + i);
        std::unordered_set<char> set2(S.begin() + i, S.end());

        std::unordered_set<char> common_letters;
        for (char c : set1) {
            if (set2.find(c) != set2.end()) {
                common_letters.insert(c);
            }
        }

        max_common_letters = std::max(max_common_letters, static_cast<int>(common_letters.size()));
    }

    std::cout << max_common_letters << std::endl;

    return 0;
}
