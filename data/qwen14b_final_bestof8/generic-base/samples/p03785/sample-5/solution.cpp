#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N; long long C,K;
    cin >> N >> C >> K;
    vector<long long> T(N);
    for(auto &t: T) cin >> t;
    sort(begin(T), end(T));
    int buses = 0;
    for(int i=0;i<N;){
        int j = i;
        while(j<N && T[j] <= T[i] + K){
            if(++j-i == C) break;
        }
        buses++;
        i = j;
    }
    cout << buses;
}
