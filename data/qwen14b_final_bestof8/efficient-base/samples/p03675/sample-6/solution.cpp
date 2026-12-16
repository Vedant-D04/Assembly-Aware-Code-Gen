#include <iostream>
#include <deque>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    deque<int> b;
    vector<int> result(n);

    for (int i = 0; i < n; ++i) {
        int a;
        cin >> a;
        b.push_back(a);
        reverse(b.begin(), b.end());
    }

    for (int i = 0; i < n; ++i) {
        result[i] = b[i];
    }

    for (int i = 0; i < n; ++i) {
        if (i > 0) cout << ' ';
        cout << result[i];
    }
    cout << '\n';

    return 0;
}
