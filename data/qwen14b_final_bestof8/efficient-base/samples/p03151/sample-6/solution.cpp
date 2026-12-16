#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<long long> A(N), B(N);
    long long totalA = 0, totalB = 0;

    for(int i = 0; i < N; ++i){
        cin >> A[i];
        totalA += A[i];
    }

    for(int i = 0; i < N; ++i){
        cin >> B[i];
        totalB += B[i];
    }

    if(totalA < totalB){
        cout << "-1\n";
        return 0;
    }

    priority_queue<pair<long long, int>> pq;
    for(int i = 0; i < N; ++i){
        if(A[i] > B[i]){
            pq.emplace(A[i] - B[i], i);
        }
    }

    long long difference = totalA - totalB;
    int changes = 0;

    while(difference > 0 && !pq.empty()){
        auto [diff, idx] = pq.top();
        pq.pop();

        long long adjust = min(diff, difference);
        difference -= adjust;
        changes++;
    }

    if(difference == 0){
        cout << changes << "\n";
    } else {
        cout << "-1\n";
    }

    return 0;
}
