#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void printSubset(int subset, const vector<int>& elements) {
    vector<int> subsetElements;
    for (int i = 0; i < elements.size(); ++i) {
        if (subset & (1 << i)) {
            subsetElements.push_back(elements[i]);
        }
    }
    cout << subset << ": ";
    for (size_t i = 0; i < subsetElements.size(); ++i) {
        if (i > 0) {
            cout << " ";
        }
        cout << subsetElements[i];
    }
    cout << endl;
}

int main() {
    int n, k;
    cin >> n;
    cin >> k;
    vector<int> elements(k);
    for (int i = 0; i < k; ++i) {
        cin >> elements[i];
    }

    sort(elements.begin(), elements.end());

    int totalSubsets = 1 << k;
    for (int i = 0; i < totalSubsets; ++i) {
        printSubset(i, elements);
    }

    return 0;
}
