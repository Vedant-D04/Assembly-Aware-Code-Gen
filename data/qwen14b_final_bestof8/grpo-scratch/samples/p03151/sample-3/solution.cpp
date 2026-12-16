#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<long long> A(N);
    vector<long long> B(N);
    
    for(int i = 0; i < N; ++i) {
        cin >> A[i];
    }
    for(int i = 0; i < N; ++i) {
        cin >> B[i];
    }
    
    long long total_A = 0;
    long long total_B = 0;
    
    for(int i = 0; i < N; ++i) {
        total_A += A[i];
        total_B += B[i];
    }
    
    if(total_A < total_B) {
        cout << "-1" << endl;
        return 0;
    }
    
    vector<pair<long long, int>> diff(N);
    
    for(int i = 0; i < N; ++i) {
        diff[i] = {A[i] - B[i], i};
    }
    
    sort(diff.begin(), diff.end(), greater<pair<long long, int>>());
    
    int changes = 0;
    long long current_total = total_A;
    
    for(int i = 0; i < N; ++i) {
        if(diff[i].first > 0 && current_total > total_B) {
            current_total -= diff[i].first;
            changes++;
        }
    }
    
    if(current_total != total_B) {
        cout << "-1" << endl;
    } else {
        cout << changes << endl;
    }
    
    return 0;
}
