#include <iostream>
#include <string>

int main() {
    int N;
    std::string S;
    std::cin >> N >> S;

    int count = 1; // Start with at least one slime
    for (int i = 1; i < N; ++i) {
        if (S[i] != S[i - 1]) {
            ++count;
        }
    }

    std::cout << count << std::endl;
    return 0;
}
