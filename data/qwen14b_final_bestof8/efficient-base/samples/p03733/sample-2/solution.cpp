#include <iostream>
#include <vector>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N;
    long long T;
    cin >> N >> T;
    
    vector<long long> times(N);
    for(auto &t : times) cin >> t;
    
    long long total_time = T;
    for(int i = 1; i < N; ++i){
        if(times[i] < times[i-1] + T){
            total_time += min(T, times[i] - times[i-1]);
        }
        else{
            total_time += T;
        }
    }
    
    cout << total_time << '\n';
    
    return 0;
}
