#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1000000 + 5;
bool present[MAXN];
int countElements = 0;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    while (q--) {
        int type;
        cin >> type;

        if (type == 0) { // insert
            int x;
            cin >> x;
            if (!present[x]) {
                present[x] = true;
                countElements++;
            }
            cout << countElements << '\n';
        } else if (type == 1) { // find
            int x;
            cin >> x;
            cout << present[x] ? 1 : 0 << '\n';
        } else if (type == 2) { // delete
            int x;
            cin >> x;
            if (present[x]) {
                present[x] = false;
                countElements--;
            }
        } else if (type == 3) { // dump
            int L, R;
            cin >> L >> R;
            for (int i = L; i <= R; ++i) {
                if (present[i]) {
                    cout << i << '\n';
                }
            }
        }
    }

    return 0;
}
