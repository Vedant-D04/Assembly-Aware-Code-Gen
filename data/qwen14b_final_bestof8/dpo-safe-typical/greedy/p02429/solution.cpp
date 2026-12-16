#include <iostream>
#include <vector>
#include <bitset>

using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> b(k);
    for (int i = 0; i < k; ++i) {
        cin >> b[i];
    }

    for (int mask = 0; mask < (1 << k); ++mask) {
        int sum = 0;
        vector<int> subset;
        for (int j = 0; j < k; ++j) {
            if (mask & (1 << j)) {
                sum |= (1 << b[j]);
                subset.push_back(b[j]);
            }
        }
        cout << sum << ": ";
        for (size_t j = 0; j < subset.size(); ++j) {
            cout << subset[j];
            if (j + 1 < subset.size()) {
                cout << " ";
            }
        }
        cout << endl;
    }

    return 0;
}
