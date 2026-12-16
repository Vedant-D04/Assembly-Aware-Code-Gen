#include <iostream>
#include <vector>

#define REP(i,a,b) for(int i=int(a);i<int(b);i++)

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<int> e(m, 0);
    REP(i, 0, m) cin >> e[i];
    vector<bool> used(n + 1, false);
    vector<int> result;

    // Process the requests
    for (int i = m - 1; i >= 0; --i) {
        int num = e[i];
        if (!used[num]) {
            used[num] = true;
            result.push_back(num);
        }
    }

    // Add remaining numbers not used in requests
    REP(i, 1, n + 1) {
        if (!used[i]) {
            result.push_back(i);
        }
    }

    // Output the result
    for (int num : result) {
        cout << num << '\n';
    }

    return 0;
}
