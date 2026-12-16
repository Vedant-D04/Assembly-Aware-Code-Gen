#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(k);
    for (int i = 0; i < k; ++i) {
        cin >> a[i];
    }

    int total_subsets = 1 << k;
    for (int mask = 0; mask < total_subsets; ++mask) {
        int subset_sum = 0;
        bool first = true;
        cout << mask << ": ";
        for (int j = 0; j < k; ++j) {
            if (mask & (1 << j)) {
                if (!first) {
                    cout << " ";
                }
                cout << a[j];
                subset_sum += 1 << a[j];
                first = false;
            }
        }
        cout << endl;
    }

    return 0;
}
