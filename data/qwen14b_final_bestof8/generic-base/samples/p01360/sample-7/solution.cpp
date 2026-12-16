#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string input;
    while (std::getline(std::cin, input)) {
        if (input == "#") break;

        int n = input.size();
        if (n == 0) continue;

        std::vector<int> prev(n, -1);
        int cnt = 0;

        for (int i = 1; i < n; ++i) {
            if (input[i] != input[i-1]) {
                if (prev[i-1] == input[i]) {
                    ++cnt;
                    prev[i] = input[i-1];
                } else {
                    prev[i] = input[i];
                }
            } else {
                prev[i] = input[i];
            }
        }

        std::cout << cnt << std::endl;
    }
    return 0;
}
