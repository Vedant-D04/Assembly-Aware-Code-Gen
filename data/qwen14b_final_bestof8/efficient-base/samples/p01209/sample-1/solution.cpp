#include <iostream>
#include <string>
#include <cmath>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string line;
    while (getline(cin, line)) {
        if (line == "0 0") break;

        int pos = line.find(' ');
        int N = stoi(line.substr(0, pos));
        string M_str = line.substr(pos + 1);

        long long M = 0;
        for (char c : M_str) {
            if (c >= '0' && c <= '9') {
                M = M * N + (c - '0');
            } else {
                M = M * N + (c - 'A' + 10);
            }
        }

        long long count = 0;
        for (long long i = N; M / i > 0; i *= N) {
            count += M / i;
        }

        cout << count << '\n';
    }

    return 0;
}
