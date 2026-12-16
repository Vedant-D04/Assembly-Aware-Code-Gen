#include <iostream>
#include <string>

using namespace std;

int main() {
    string s, t;
    cin >> s >> t;

    int ns = s.size();
    int nt = t.size();

    int i = 0, j = 0;
    while (j < nt && i < 10000000000LL * ns) {
        if (s[i % ns] == t[j]) {
            ++j;
        }
        ++i;
    }

    if (j == nt) {
        cout << i;
    } else {
        cout << -1;
    }

    return 0;
}
