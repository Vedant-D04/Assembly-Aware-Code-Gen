#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void printSubset(int d, const vector<int>& subset) {
    cout << d << ": ";
    for (size_t i = 0; i < subset.size(); ++i) {
        cout << subset[i];
        if (i != subset.size() - 1) {
            cout << " ";
        }
    }
    cout << endl;
}

void enumerateSubsets(int n, int k, const vector<int>& T) {
    vector<int> subset;
    vector<bool> used(k, false);

    auto generateSubsets = [&](auto&& self, int index) -> void {
        printSubset(index, subset);
        for (int i = 0; i < k; ++i) {
            if (!used[i] && (index == 0 || (index & (1 << T[i])) != 0)) {
                used[i] = true;
                subset.push_back(T[i]);
                self(self, index | (1 << T[i]));
                subset.pop_back();
                used[i] = false;
            }
        }
    };

    generateSubsets(generateSubsets, 0);
}

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> T(k);
    for (int i = 0; i < k; ++i) {
        cin >> T[i];
    }

    enumerateSubsets(n, k, T);

    return 0;
}
