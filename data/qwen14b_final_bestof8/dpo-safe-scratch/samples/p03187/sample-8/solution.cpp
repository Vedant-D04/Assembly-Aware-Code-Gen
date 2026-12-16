#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main(){
    long long L, N;
    cin >> L >> N;
    vector<long long> X(N);
    for(auto &x: X) cin >> x;
    sort(X.begin(), X.end());
    long long max_distance = 0;
    for(int i=0;i<N;i++){
        long long left_distance = X[i];
        long long right_distance = L - X[i];
        if(i > 0){
            left_distance += X[i] - X[i-1];
        }
        if(i < N-1){
            right_distance += X[i+1] - X[i];
        }
        max_distance = max(max_distance, max(left_distance, right_distance));
    }
    cout << max_distance << endl;
    return 0;
}
