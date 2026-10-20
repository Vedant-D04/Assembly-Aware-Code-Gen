#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n, m, l;
    cin >> n >> m >> l;

    vector<vector<int>> A(n, vector<int>(m));
    vector<vector<int>> B(m, vector<int>(l));
    vector<vector<int>> C(n, vector<int>(l, 0));

    // Read matrix A
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            cin >> A[i][j];
        }
    }

    // Read matrix B
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < l; ++j) {
            cin >> B[i][j];
        }
    }

    // Compute matrix C
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < l; ++j) {
            for (int k = 0; k < m; ++k) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    // Print matrix C
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < l; ++j) {
            cout << C[i][j];
            if (j < l - 1) {
                cout << " ";
            }
        }
        cout << endl;
    }

    return 0;
}
