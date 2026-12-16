#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    cin >> N;
    while(N--) {
        int a, b, c;
        cin >> a >> b >> c;
        vector<int> sides = {a, b, c};
        sort(sides.begin(), sides.end());
        if(sides[0]*sides[0] + sides[1]*sides[1] == sides[2]*sides[2]) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }
    return 0;
}
