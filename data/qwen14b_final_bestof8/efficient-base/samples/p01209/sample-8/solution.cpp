#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    auto getDigit = [](char c) -> int {
        if (c >= '0' && c <= '9') return c - '0';
        else return c - 'A' + 10;
    };

    while (true) {
        int N;
        string M;
        cin >> N >> M;
        if (N == 0 && M == "0") break;

        vector<int> num(M.size());
        for (int i = 0; i < M.size(); ++i) {
            num[i] = getDigit(M[M.size() - 1 - i]);
        }

        int result = 0;
        for (int base = N; base <= num.back(); base *= N) {
            for (int i = 0; i < num.size(); ++i) {
                result += num[i] / base;
                if (i < num.size() - 1) {
                    num[i + 1] += (num[i] % base) * N;
                }
            }
        }

        cout << result << '\n';
    }

    return 0;
}
