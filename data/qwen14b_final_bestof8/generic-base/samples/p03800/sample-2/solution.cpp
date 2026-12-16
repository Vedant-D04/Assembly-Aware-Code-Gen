#include <iostream>
#include <string>

std::string solve(int N, const std::string& s) {
    std::string result(N, 'S');
    for (int i = 0; i < N; ++i) {
        char left = (i == 0) ? s[N - 1] : s[i - 1];
        char right = (i == N - 1) ? s[0] : s[i + 1];
        if (s[i] == 'o' && left != right) return "-1";
        if (s[i] == 'x' && left == right) return "-1";
    }
    return result;
}

int main() {
    int N;
    std::cin >> N;
    std::string s;
    std::cin >> s;
    std::cout << solve(N, s) << std::endl;
    return 0;
}
