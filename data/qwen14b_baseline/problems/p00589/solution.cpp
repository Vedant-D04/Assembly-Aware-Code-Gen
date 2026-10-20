#include <iostream>
#include <string>
#include <vector>

std::string decode(const std::string& input) {
    std::string result;
    int n = input.size();
    for (int i = 0; i < n;) {
        if (input[i] == '0') {
            int count = 1;
            while (i + count < n && input[i + count] == '0') {
                ++count;
            }
            if (count > 1) {
                result.append(count - 1, ' ');
            } else {
                result += ' ';
            }
            i += count;
        } else {
            int num = input[i] - '0';
            int count = 1;
            while (i + count < n && input[i + count] == input[i]) {
                ++count;
            }
            std::string chars;
            if (num == 1) {
                chars = ".,";
            } else if (num == 2) {
                chars = "abcABC";
            } else if (num == 3) {
                chars = "defDEF";
            } else if (num == 4) {
                chars = "ghiGHI";
            } else if (num == 5) {
                chars = "jklJKL";
            } else if (num == 6) {
                chars = "mnoMNO";
            } else if (num == 7) {
                chars = "pqrsPQRS";
            } else if (num == 8) {
                chars = "tuvTUV";
            } else if (num == 9) {
                chars = "wxyzWXYZ";
            }
            result += chars[(count - 1) % chars.size()];
            i += count;
        }
    }
    return result;
}

int main() {
    std::string line;
    while (std::getline(std::cin, line)) {
        std::cout << decode(line) << std::endl;
    }
    return 0;
}
