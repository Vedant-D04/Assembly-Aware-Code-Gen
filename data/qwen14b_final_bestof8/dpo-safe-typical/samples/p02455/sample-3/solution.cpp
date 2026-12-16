#include <iostream>
#include <unordered_set>
#include <vector>

using namespace std;

int main() {
    int q;
    cin >> q;

    unordered_set<int> S;
    vector<string> results(q);

    int query, x;

    for (int i = 0; i < q; ++i) {
        cin >> query >> x;
        if (query == 0) {
            S.insert(x);
            results[i] = to_string(S.size());
        } else {
            results[i] = (S.find(x) != S.end()) ? "1" : "0";
        }
    }

    for (const string& result : results) {
        cout << result << '\n';
    }

    return 0;
}
