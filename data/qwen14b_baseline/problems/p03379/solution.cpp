#include <iostream>
#include <vector>
#include <set>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<int> X(N);
    for (int i = 0; i < N; ++i) {
        cin >> X[i];
    }

    // Multiset to keep track of the elements
    multiset<int> left, right;
    for (int i = 0; i < N; ++i) {
        if (left.size() == right.size()) {
            right.insert(X[i]);
            left.insert(*right.begin());
            right.erase(right.begin());
        } else {
            left.insert(X[i]);
            right.insert(*left.rbegin());
            left.erase(prev(left.end()));
        }
    }

    vector<int> B(N);
    for (int i = 0; i < N; ++i) {
        int x = X[i];
        if (x <= *left.rbegin()) {
            left.erase(left.find(x));
            if (left.size() < right.size()) {
                left.insert(*right.begin());
                right.erase(right.begin());
            }
        } else {
            right.erase(right.find(x));
            if (left.size() > right.size()) {
                right.insert(*left.rbegin());
                left.erase(prev(left.end()));
            }
        }

        B[i] = *left.rbegin();

        if (x <= *left.rbegin()) {
            left.insert(x);
            if (left.size() > right.size()) {
                right.insert(*left.rbegin());
                left.erase(prev(left.end()));
            }
        } else {
            right.insert(x);
            if (left.size() < right.size()) {
                left.insert(*right.begin());
                right.erase(right.begin());
            }
        }
    }

    for (int i = 0; i < N; ++i) {
        cout << B[i] << "\n";
    }

    return 0;
}
