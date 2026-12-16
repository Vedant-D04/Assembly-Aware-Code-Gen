#include <iostream>
#include <vector>

using namespace std;

int main() {
    int R, C, N;
    cin >> R >> C >> N;
    
    vector<int> x(N), y(N);
    vector<long> a(N);
    
    for (int i = 0; i < N; ++i) {
        cin >> x[i] >> y[i] >> a[i];
        --x[i]; --y[i];
    }
    
    vector<vector<long>> sum(R, vector<long>(C, -1));
    
    for (int i = 0; i < N; ++i) {
        if (sum[x[i]][y[i]] == -1) {
            sum[x[i]][y[i]] = a[i];
        } else if (sum[x[i]][y[i]] != a[i]) {
            cout << "No\n";
            return 0;
        }
    }
    
    for (int i = 0; i < R; ++i) {
        for (int j = 0; j < C; ++j) {
            if (sum[i][j] == -1) {
                if (i + 1 < R && j + 1 < C) {
                    sum[i][j] = sum[i + 1][j] - sum[i][j + 1] + sum[i + 1][j + 1];
                } else if (i + 1 < R) {
                    sum[i][j] = sum[i + 1][j];
                } else if (j + 1 < C) {
                    sum[i][j] = sum[i][j + 1];
                } else {
                    sum[i][j] = 0;
                }
            }
            if (i + 1 < R && j + 1 < C && sum[i][j] + sum[i + 1][j + 1] != sum[i + 1][j] + sum[i][j + 1]) {
                cout << "No\n";
                return 0;
            }
        }
    }
    
    cout << "Yes\n";
    return 0;
}
