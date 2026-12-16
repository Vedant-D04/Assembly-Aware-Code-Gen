#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<int> A(N), B(N);
    long long sumA = 0, sumB = 0;
    
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
        sumA += A[i];
    }
    
    for (int i = 0; i < N; ++i) {
        cin >> B[i];
        sumB += B[i];
    }
    
    if (sumA < sumB) {
        cout << -1 << endl;
        return 0;
    }
    
    vector<pair<int, int>> diff;
    
    for (int i = 0; i < N; ++i) {
        if (A[i] > B[i]) {
            diff.emplace_back(B[i], A[i] - B[i]);
        }
    }
    
    sort(diff.begin(), diff.end());
    
    long long currentSum = sumA;
    int changes = 0;
    
    for (auto [b, extra] : diff) {
        if (currentSum >= sumB) {
            break;
        }
        currentSum -= b;
        currentSum += extra;
        ++changes;
    }
    
    if (currentSum < sumB) {
        cout << -1 << endl;
    } else {
        cout << N - diff.size() + changes << endl;
    }
    
    return 0;
}
