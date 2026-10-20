#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }

    // Transform the array to B where B[i] = A[i] - i
    vector<int> B(N);
    for (int i = 0; i < N; ++i) {
        B[i] = A[i] - i;
    }

    // Sort the transformed array
    sort(B.begin(), B.end());

    // The median minimizes the sum of absolute deviations
    int median = B[N / 2];
    long long sadness = 0;
    for (int i = 0; i < N; ++i) {
        sadness += abs(B[i] - median);
    }

    cout << sadness << endl;
    return 0;
}
