#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

int main() {
    while (true) {
        int n;
        cin >> n;
        if (n == 0) break;

        unordered_map<int, long long> sales;
        vector<int> ids;

        for (int i = 0; i < n; ++i) {
            int id, p, q;
            cin >> id >> p >> q;
            sales[id] += static_cast<long long>(p) * q;
            if (sales[id] >= 1000000 && find(ids.begin(), ids.end(), id) == ids.end()) {
                ids.push_back(id);
            }
        }

        if (!ids.empty()) {
            for (int id : ids) {
                cout << id << endl;
            }
        } else {
            cout << "NA" << endl;
        }
    }
    return 0;
}
