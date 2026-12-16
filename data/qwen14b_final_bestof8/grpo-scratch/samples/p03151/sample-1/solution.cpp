#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<long long> A(N), B(N);
    for(int i = 0; i < N; ++i) {
        cin >> A[i];
    }
    for(int i = 0; i < N; ++i) {
        cin >> B[i];
    }
    
    long long totalA = 0, totalB = 0;
    vector<pair<long long, int>> diff;
    
    for(int i = 0; i < N; ++i) {
        totalA += A[i];
        totalB += B[i];
        if(B[i] > A[i]) {
            diff.push_back({B[i] - A[i], i});
        }
    }
    
    if(totalA < totalB) {
        cout << -1 << endl;
        return 0;
    }
    
    sort(diff.begin(), diff.end(), greater<>());
    
    long long currentTotal = totalA;
    int changes = 0;
    
    for(const auto& d : diff) {
        long long needed = d.first;
        if(currentTotal - needed >= totalB) {
            currentTotal -= needed;
            ++changes;
        } else {
            break;
        }
    }
    
    cout << N - changes << endl;
    
    return 0;
}
