#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, M, K;
    cin >> N >> M >> K;

    vector<int> A(N);
    vector<int> B(M);

    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }

    for (int i = 0; i < M; ++i) {
        cin >> B[i];
    }

    // Sort both arrays
    sort(A.begin(), A.end());
    sort(B.begin(), B.end());

    int total_books = 0;
    int i = 0, j = 0;

    while (K > 0 && (i < N || j < M)) {
        if (i < N && (j >= M || A[i] <= B[j])) {
            K -= A[i];
            ++i;
        } else if (j < M) {
            K -= B[j];
            ++j;
        }
        if (K >= 0) {
            ++total_books;
        }
    }

    cout << total_books << endl;

    return 0;
}
