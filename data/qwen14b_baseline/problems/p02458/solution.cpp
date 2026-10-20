#include <iostream>
#include <map>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int q;
    cin >> q;
    
    map<int, int> multiSet;
    vector<pair<int, int>> dumpQueries;
    
    for (int i = 0; i < q; ++i) {
        int op;
        cin >> op;
        
        if (op == 0) { // insert
            int x;
            cin >> x;
            multiSet[x]++;
            cout << multiSet.size() << endl;
        } else if (op == 1) { // find
            int x;
            cin >> x;
            cout << multiSet[x] << endl;
        } else if (op == 2) { // delete
            int x;
            cin >> x;
            multiSet.erase(x);
        } else if (op == 3) { // dump
            int L, R;
            cin >> L >> R;
            dumpQueries.emplace_back(L, R);
        }
    }
    
    for (const auto& [L, R] : dumpQueries) {
        for (const auto& [key, value] : multiSet) {
            if (key >= L && key <= R) {
                for (int j = 0; j < value; ++j) {
                    cout << key << endl;
                }
            }
        }
    }
    
    return 0;
}
