#include <iostream>
#include <unordered_set>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n;
    cin >> n;
    unordered_set<int> S;
    int num_elements = 0;

    for (int i = 0; i < n; ++i) {
        int query;
        cin >> query;
        if (query == 0) {
            int x;
            cin >> x;
            S.insert(x);
            num_elements++;
            cout << num_elements << endl;
        } else if (query == 1) {
            int x;
            cin >> x;
            if (S.find(x) != S.end()) {
                cout << 1 << endl;
            } else {
                cout << 0 << endl;
            }
        } else if (query == 2) {
            int L, R;
            cin >> L >> R;
            int count = 0;
            for (int x : S) {
                if (L <= x && x <= R) {
                    count++;
                }
            }
            cout << count << endl;
        } else if (query == 3) {
            int L, R;
            cin >> L >> R;
            vector<int> sorted_S(S.begin(), S.end());
            sort(sorted_S.begin(), sorted_S.end());
            for (int x = L; x <= R; ++x) {
                auto it = lower_bound(sorted_S.begin(), sorted_S.end(), x);
                if (it != sorted_S.end() && *it == x) {
                    cout << x << endl;
                }
            }
        }
    }

    return 0;
}
