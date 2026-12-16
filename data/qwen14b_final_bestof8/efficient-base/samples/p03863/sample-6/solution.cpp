#include <iostream>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    int n = s.size();
    int count = 0;

    for (int i = 1; i < n - 1; ++i) {
        if (s[i] != s[i - 1] && s[i] != s[i + 1]) {
            ++count;
        }
    }

    if (count % 2 == 1) {
        cout << "First\n";
    } else {
        cout << "Second\n";
    }

    return 0;
}
