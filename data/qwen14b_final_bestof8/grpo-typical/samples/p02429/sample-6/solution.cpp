#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n, k;
    cin >> n;
    cin >> k;

    vector<int> b(k);
    for (int i = 0; i < k; ++i) {
        cin >> b[i];
    }

    for (int mask = 0; mask < (1 << k); ++mask) {
        int cnt = 0;
        vector<int> subset;
        for (int j = 0; j < k; ++j) {
            if (mask & (1 << j)) {
                cnt |= (1 << b[j]);
                subset.push_back(b[j]);
            }
        }
        cout << cnt << ": ";
        for (size_t j = 0; j < subset.size(); ++j) {
            if (j > 0) cout << " ";
            cout << subset[j];
        }
        cout << endl;
    }

    return 0;
}
