#include <bits/stdc++.h>
using namespace std;

void printSubset(int d, vector<int> &subset) {
    cout << d << ": ";
    for (int i = 0; i < subset.size(); ++i) {
        if (i > 0) cout << " ";
        cout << subset[i];
    }
    cout << "\n";
}

void enumerateSubsets(int n, vector<int> &T) {
    int mask = (1 << T.size()) - 1;
    do {
        vector<int> subset;
        int decimalValue = 0;
        for (int i = 0; i < T.size(); ++i) {
            if (mask & (1 << i)) {
                subset.push_back(T[i]);
                decimalValue |= (1 << T[i]);
            }
        }
        sort(subset.begin(), subset.end());
        printSubset(decimalValue, subset);
    } while (prev_permutation(mask, mask + (1 << T.size())));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    cin >> n;
    
    int k;
    cin >> k;
    vector<int> T(k);
    for (int i = 0; i < k; ++i) {
        cin >> T[i];
    }
    
    enumerateSubsets(n, T);
    
    return 0;
}
