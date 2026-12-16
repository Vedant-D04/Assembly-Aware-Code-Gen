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
    for(int i = 0; i < N; ++i) {
        totalA += A[i];
        totalB += B[i];
    }
    
    if(totalA < totalB) {
        cout << -1 << endl;
        return 0;
    }
    
    vector<pair<long long, long long>> diff;
    for(int i = 0; i < N; ++i) {
        if(A[i] > B[i]) {
            diff.push_back({B[i], A[i] - B[i]});
        }
    }
    
    sort(diff.begin(), diff.end(), [](const pair<long long, long long>& a, const pair<long long, long long>& b) {
        return a.second > b.second;
    });
    
    long long excess = totalA - totalB;
    int changes = 0;
    
    for(const auto& d : diff) {
        if(excess <= 0) break;
        if(d.second <= excess) {
            excess -= d.second;
            ++changes;
        } else {
            break;
        }
    }
    
    if(excess > 0) {
        cout << -1 << endl;
    } else {
        cout << changes << endl;
    }
    
    return 0;
}
