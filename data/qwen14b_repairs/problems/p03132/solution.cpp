#include <algorithm>
#include <iostream>
#include <vector>
#include <numeric>
#include <cmath>

using namespace std;

int main() {
    int L;
    cin >> L;
    vector<long long> A(L);
    for (int i = 0; i < L; ++i) {
        cin >> A[i];
    }

    long long total_stones = accumulate(A.begin(), A.end(), 0LL);
    long long max_stones = *max_element(A.begin(), A.end());

    cout << max(0LL, total_stones - max_stones) << endl;

    return 0;
}
