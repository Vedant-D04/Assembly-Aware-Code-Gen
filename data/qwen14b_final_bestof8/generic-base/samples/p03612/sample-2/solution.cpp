#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    cin >> N;
    vector<int> p(N);
    for (int i = 0; i < N; ++i) {
        cin >> p[i];
    }
    
    int swaps = 0;
    for (int i = 0; i < N; ++i) {
        if (p[i] == i + 1) {
            continue;
        }
        for (int j = i + 1; j < N; ++j) {
            if (p[j] == i + 1) {
                swap(p[i], p[j]);
                ++swaps;
                break;
            }
        }
    }
    
    cout << swaps << endl;
    return 0;
}
