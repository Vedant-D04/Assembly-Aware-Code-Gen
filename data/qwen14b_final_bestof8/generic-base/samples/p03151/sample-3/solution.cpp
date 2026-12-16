#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<long long> A(N), B(N);
    for(auto &x: A) cin >> x;
    for(auto &x: B) cin >> x;
    
    long long total_A = 0, total_B = 0;
    for(int i = 0; i < N; ++i) {
        total_A += A[i];
        total_B += B[i];
    }
    
    if(total_A < total_B) {
        cout << -1 << endl;
        return 0;
    }
    
    long long diff = total_A - total_B;
    vector<pair<long long, int>> differences;
    
    for(int i = 0; i < N; ++i) {
        if(A[i] > B[i]) {
            differences.emplace_back(A[i] - B[i], i);
        }
    }
    
    sort(differences.rbegin(), differences.rend());
    
    int changes = 0;
    long long used_diff = 0;
    
    for(const auto &p: differences) {
        if(used_diff + p.first <= diff) {
            used_diff += p.first;
            ++changes;
        } else {
            break;
        }
    }
    
    if(used_diff != diff) {
        cout << -1 << endl;
    } else {
        cout << changes << endl;
    }
    
    return 0;
}
