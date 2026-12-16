#include <bits/stdc++.h>
using namespace std;

int main() {
    int a, b;
    while (cin >> a >> b, a) {
        unordered_map<int, int> seen;
        int c = 0, g = __gcd(a, b);
        a /= g, b /= g;
        int start = -1, len = 0;
        while (!seen.count(a)) {
            seen[a] = c++;
            a = (a * 10) % b;
            if (a == 0) {
                start = 0;
                break;
            }
        }
        if (seen.count(a)) {
            start = seen[a];
            len = c - start;
        }
        cout << start << ' ' << len << '\n';
    }
}
