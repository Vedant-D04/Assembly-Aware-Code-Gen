#include <iostream>
#include <string>
using namespace std;

bool is_acgt(char c) {
    return c == 'A' || c == 'C' || c == 'G' || c == 'T';
}

int main() {
    string s;
    cin >> s;
    int n = s.size();
    int max_len = 0;

    for (int i = 0; i < n; ++i) {
        if (is_acgt(s[i])) {
            int len = 1;
            for (int j = i + 1; j < n && is_acgt(s[j]); ++j) {
                ++len;
            }
            if (len > max_len) {
                max_len = len;
            }
        }
    }

    cout << max_len << endl;
    return 0;
}
