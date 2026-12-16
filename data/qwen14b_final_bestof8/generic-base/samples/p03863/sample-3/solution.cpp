#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cin >> s;
    int n = s.size();
    bool can_remove = false;
    for (int i = 1; i < n - 1; ++i) {
        if (s[i] != s[i - 1] && s[i] != s[i + 1]) {
            can_remove = true;
            break;
        }
    }
    if (can_remove && n % 2 == 1) {
        cout << "First";
    } else {
        cout << "Second";
    }
    return 0;
}
