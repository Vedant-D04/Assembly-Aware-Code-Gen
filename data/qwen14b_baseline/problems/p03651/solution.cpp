#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, K;
    cin >> N >> K;
    vector<int> A(N);
    for (int &a : A) {
        cin >> a;
    }

    // Find the minimum value in the array
    int min_val = *min_element(A.begin(), A.end());

    // Check if K is achievable
    if (K >= min_val && (K - min_val) % 2 == 0) {
        cout << "POSSIBLE" << endl;
    } else {
        cout << "IMPOSSIBLE" << endl;
    }

    return 0;
}
