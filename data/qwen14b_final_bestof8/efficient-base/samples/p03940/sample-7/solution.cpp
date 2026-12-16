#include <iostream>
#include <vector>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    long long E, T;
    cin >> N >> E >> T;

    vector<long long> x(N);
    for(auto &xi : x) cin >> xi;

    long long ans = 0;
    long long current_pos = 0;
    for(int i=0; i<N; ++i){
        long long distance_to_bear = x[i] - current_pos;
        ans += distance_to_bear;
        current_pos = x[i];
        ans += T;
    }

    ans += E - current_pos;
    cout << ans;
}
