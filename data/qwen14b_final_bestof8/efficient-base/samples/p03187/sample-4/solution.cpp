#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll L, N;
    cin >> L >> N;
    
    vector<ll> X(N);
    for(int i=0;i<N;i++) cin >> X[i];

    ll total_distance = 0;

    int left = 0, right = N - 1;
    bool clockwise = true;

    while(left <= right){
        if(clockwise){
            total_distance += (X[left] - (left > 0 ? X[left - 1] : 0));
            left++;
        } else {
            total_distance += (L - X[right] + (right < N - 1 ? X[right + 1] : 0));
            right--;
        }
        clockwise = !clockwise;
    }

    cout << total_distance << '\n';
}
