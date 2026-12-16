#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n && n != 0) {
        vector<int> cards(n);
        for (int i = 0; i < n; ++i) {
            cin >> cards[i];
        }

        vector<int> order(n);
        for (int i = 0; i < n; ++i) {
            order[i] = i;
        }

        bool found = false;
        do {
            vector<int> played;
            bool valid = true;
            for (int i = 0; i < n; ++i) {
                int sum = 0;
                for (int j : played) {
                    sum += cards[j];
                }
                bool conquered = false;
                for (int j = 0; j <= i; ++j) {
                    if (sum % cards[order[j]] == 0) {
                        conquered = true;
                        break;
                    }
                }
                if (!conquered) {
                    valid = false;
                    break;
                }
                played.push_back(order[i]);
            }
            if (valid) {
                for (int i = 0; i < n; ++i) {
                    cout << cards[order[i]] << (i < n - 1 ? ' ' : '\n');
                }
                found = true;
                break;
            }
        } while (next_permutation(order.begin(), order.end()));

        if (!found) {
            cout << "No\n";
        }
    }

    return 0;
}
