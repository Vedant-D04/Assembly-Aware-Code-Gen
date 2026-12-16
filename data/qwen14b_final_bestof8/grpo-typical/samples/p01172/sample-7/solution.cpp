#include <bits/stdc++.h>
using namespace std;

int main() {
    int a, b;
    while (cin >> a >> b, a) {
        set<int> seen;
        int c = 0;
        int g = gcd(a, b);
        a /= g, b /= g;
        while (seen.find(a) == seen.end()) {
            seen.insert(a);
            a = (a * 10) % b;
            c++;
        }
        int start = c - 1;
        int length = c - seen.find(a)->first;
        cout << start << ' ' << length << '\n';
    }
}
