#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<long long> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }
    
    // Find the minimum health value among all monsters
    long long min_health = *min_element(A.begin(), A.end());
    
    // The minimum possible final health of the last monster alive
    cout << min_health << endl;
    
    return 0;
}
