#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> S;
    int num_elements = 0;

    for (int i = 0; i < n; ++i) {
        int query;
        cin >> query;
        if (query == 0) {
            int x;
            cin >> x;
            S.push_back(x);
            num_elements++;
            cout << num_elements << endl;
        } else if (query == 1) {
            int x;
            cin >> x;
            auto it = find(S.begin(), S.end(), x);
            if (it != S.end()) {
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
            sort(S.begin(), S.end());
            for (int x = L; x <= R; ++x) {
                cout << x << endl;
            }
        }
    }

    return 0;
}
