#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cin >> s;
    int n = s.size();
    int max_len = 0;
    for (int i = 0; i < n; ++i) {
        int len = 0;
        for (int j = i; j < n; ++j) {
            if (s[j] == 'A' || s[j] == 'C' || s[j] == 'G' || s[j] == 'T') {
                ++len;
            } else {
                break;
            }
            max_len = max(max_len, len);
        }
    }
    cout << max_len << endl;
    return 0;
}
