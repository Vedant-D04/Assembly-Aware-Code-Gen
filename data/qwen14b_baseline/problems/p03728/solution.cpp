#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<int> p(N);
    for (int i = 0; i < N; ++i) {
        cin >> p[i];
    }

    int operations = 0;
    while (!is_sorted(p.begin(), p.end())) {
        vector<int> high, low;
        int max_val = 0;
        for (int i = 0; i < N; ++i) {
            if (p[i] > max_val) {
                high.push_back(p[i]);
                max_val = p[i];
            } else {
                low.push_back(p[i]);
            }
        }
        p = low;
        p.insert(p.end(), high.begin(), high.end());
        ++operations;
    }

    cout << operations << endl;
    return 0;
}
