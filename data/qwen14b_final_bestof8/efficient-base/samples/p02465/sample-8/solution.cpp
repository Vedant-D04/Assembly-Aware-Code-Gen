#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> A(n);
    for (int i = 0; i < n; ++i) {
        cin >> A[i];
    }

    int m;
    cin >> m;
    vector<int> B(m);
    for (int i = 0; i < m; ++i) {
        cin >> B[i];
    }

    int i = 0, j = 0;
    while (i < n && j < m) {
        if (A[i] == B[j]) {
            ++i;
            ++j;
        } else if (A[i] < B[j]) {
            cout << A[i] << '\n';
            ++i;
        } else {
            ++j;
        }
    }

    while (i < n) {
        cout << A[i] << '\n';
        ++i;
    }

    return 0;
}
