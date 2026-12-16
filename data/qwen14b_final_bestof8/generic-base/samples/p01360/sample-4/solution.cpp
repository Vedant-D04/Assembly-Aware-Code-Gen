#include <iostream>
#include <string>

int main() {
    std::string line;
    while (std::getline(std::cin, line)) {
        if (line == "#") break;
        int n = line.size();
        int left = 0, right = 0;
        int violations = 0;
        for (int i = 0; i < n; ++i) {
            int dir = line[i] - '0';
            if ((dir & 1) && left == 0) {
                left = dir;
            } else if (!(dir & 1) && right == 0) {
                right = dir;
            } else if (dir & 1) {
                if (left != 0 && left != dir) {
                    violations++;
                }
                left = dir;
                right = 0;
            } else {
                if (right != 0 && right != dir) {
                    violations++;
                }
                right = dir;
                left = 0;
            }
        }
        std::cout << violations << '\n';
    }
    return 0;
}
