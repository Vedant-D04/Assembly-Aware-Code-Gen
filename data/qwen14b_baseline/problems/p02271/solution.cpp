#include <iostream>
#include <vector>

using namespace std;

bool solve(const vector<int>& A, int p, int t) {
    if (t == 0) return true;
    if (p >= A.size()) return false;
    return solve(A, p + 1, t - A[p]) || solve(A, p + 1, t);
}

int main() {
    int n;
    cin >> n;
    vector<int> A(n);
    for (int i = 0; i < n; ++i) {
        cin >> A[i];
    }
    
    int q;
    cin >> q;
    vector<int> M(q);
    for (int i = 0; i < q; ++i) {
        cin >> M[i];
    }
    
    for (int i = 0; i < q; ++i) {
        if (solve(A, 0, M[i])) {
            cout << "yes\n";
        } else {
            cout << "no\n";
        }
    }
    
    return 0;
}
