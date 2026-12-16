#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, X;
    cin >> N >> X;

    vector<int> mi(N);
    int sum_mi = 0;
    for(int i = 0; i < N; ++i) {
        cin >> mi[i];
        sum_mi += mi[i];
    }

    // First, we ensure that we have at least one of each type
    for(int i = 0; i < N; ++i) {
        X -= mi[i];
    }

    // Now, we try to maximize the number of additional doughnuts we can make
    // We sort the mi array to try to use the smallest mi first
    sort(mi.begin(), mi.end());

    int additional_doughnuts = 0;
    for(int i = 0; i < N; ++i) {
        if(X >= mi[i]) {
            additional_doughnuts += X / mi[i];
            X %= mi[i];
        }
    }

    // The total number of doughnuts is the initial N (one of each type) plus the additional doughnuts
    cout << N + additional_doughnuts << endl;

    return 0;
}
