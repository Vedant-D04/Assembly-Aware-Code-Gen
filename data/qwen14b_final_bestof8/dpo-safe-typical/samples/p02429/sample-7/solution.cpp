#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> b(k);
    for (int i = 0; i < k; ++i) {
        cin >> b[i];
    }

    int total_subsets = 1 << k;
    for (int mask = 0; mask < total_subsets; ++mask) {
        int subset_value = 0;
        vector<int> elements;
        for (int j = 0; j < k; ++j) {
            if (mask & (1 << j)) {
                subset_value |= (1 << b[j]);
                elements.push_back(b[j]);
            }
        }
        cout << subset_value << ":";
        for (size_t i = 0; i < elements.size(); ++i) {
            cout << (i == 0 ? " " : " ") << elements[i];
        }
        cout << endl;
    }
    return 0;
}
