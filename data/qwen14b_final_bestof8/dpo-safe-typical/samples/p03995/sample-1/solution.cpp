#include <cstdio>
#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;

typedef long long ll;

int main() {
    int R, C, N;
    scanf("%d%d%d", &R, &C, &N);
    
    vector<int> X(N), Y(N);
    vector<ll> A(N);
    for(int i = 0; i < N; i++) {
        scanf("%d%d%lld", &X[i], &Y[i], &A[i]);
        X[i]--; Y[i]--;
    }
    
    vector<ll> row(R, 0), col(C, 0);
    vector<bool> has_row(R, false), has_col(C, false);
    
    for(int i = 0; i < N; i++) {
        if(has_row[X[i]] && has_col[Y[i]]) {
            if(row[X[i]] + col[Y[i]] != A[i]) {
                printf("No\n");
                return 0;
            }
        } else if(has_row[X[i]]) {
            col[Y[i]] = A[i] - row[X[i]];
            has_col[Y[i]] = true;
        } else if(has_col[Y[i]]) {
            row[X[i]] = A[i] - col[Y[i]];
            has_row[X[i]] = true;
        } else {
            row[X[i]] = 0;
            col[Y[i]] = A[i];
            has_row[X[i]] = true;
            has_col[Y[i]] = true;
        }
    }
    
    printf("Yes\n");
    return 0;
}
