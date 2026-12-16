#include <iostream>
#include <string>

using namespace std;

int main() {
    string s, t;
    cin >> s >> t;

    int ns = s.size();
    int nt = t.size();
    int pos = 0;

    for (int i = 0; i < ns * 100; ++i) {
        if (pos == nt) break;
        if (s[i % ns] == t[pos]) ++pos;
    }

    if (pos == nt) {
        cout << (ns * 100) / nt * nt + ns << endl;
    } else {
        cout << -1 << endl;
    }

    return 0;
}
