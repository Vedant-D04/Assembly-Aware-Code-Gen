#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string line;
    while (std::getline(std::cin, line)) {
        if (line == "#") break;

        int n = line.size();
        int violations = 0;
        char last_step = '0';

        for (int i = 0; i < n; ++i) {
            if (i % 2 == 0) { // Left foot step
                if (last_step != '0' && last_step == line[i]) {
                    ++violations;
                }
                last_step = line[i];
            } else { // Right foot step
                if (last_step != '0' && last_step == line[i]) {
                    ++violations;
                }
                last_step = line[i];
            }
        }

        std::cout << violations << '\n';
    }

    return 0;
}
