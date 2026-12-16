#include <iostream>
#include <string>

using namespace std;

int main() {
    string s, t;
    cin >> s >> t;

    int n = s.size(), m = t.size();
    int count = 0;

    for (char ch : t) {
        bool found = false;
        for (int i = count; i < n; ++i) {
            if (s[i] == ch) {
                count = i + 1;
                found = true;
                break;
            }
        }
        if (!found) {
            cout << "-1";
            return 0;
        }
    }

    cout << count;
    return 0;
}
