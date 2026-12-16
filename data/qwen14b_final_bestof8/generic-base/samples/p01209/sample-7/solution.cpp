#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

int main() {
    std::string line;
    while (std::getline(std::cin, line)) {
        if (line == "0 0") break;

        int N = 0;
        for (int i = 0; i < line.size(); ++i) {
            if (line[i] == ' ') {
                N = std::stoi(line.substr(0, i));
                break;
            }
        }

        std::string M = line.substr(line.find(' ') + 1);

        long long num = 0;
        for (char c : M) {
            num = num * N + (c >= 'A' ? c - 'A' + 10 : c - '0');
        }

        long long count = 0;
        for (long long i = N; i <= num; i *= N) {
            count += num / i;
        }

        std::cout << count << std::endl;
    }

    return 0;
}
