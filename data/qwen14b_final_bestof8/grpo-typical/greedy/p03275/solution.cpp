#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MN = 100005;
int n, a[MN], b[MN];
multiset<int> ms;

inline void add(int x) {
    ms.insert(x);
}

inline void remove(int x) {
    ms.erase(ms.find(x));
}

inline int get_median() {
    auto it = ms.begin();
    advance(it, ms.size() / 2);
    return *it;
}

int main() {
    cin >> n;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        b[i] = a[i];
    }
    sort(b, b + n);
    int m = unique(b, b + n) - b;

    int l = 0, r = m - 1, ans = 0;
    while (l <= r) {
        int mid = (l + r) >> 1;
        ms.clear();
        bool found = false;
        for (int i = 0; i < n; ++i) {
            add(a[i]);
            if (i >= mid) {
                if (get_median() >= b[mid]) {
                    found = true;
                    break;
                }
                remove(a[i - mid]);
            }
        }
        if (found) {
            ans = mid;
            l = mid + 1;
        } else {
            r = mid - 1;
        }
    }
    cout << b[ans] << "\n";
}
