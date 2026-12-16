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
    for(int i=0; i<N; ++i){
        cin >> times[i];
    }
    
    long long total_time = 0;
    long long current_end = 0;
    
    for(int i=0; i<N; ++i){
        if(times[i] >= current_end){
            total_time += T;
            current_end = times[i] + T;
        } else {
            if(times[i] + T > current_end){
                total_time += times[i] + T - current_end;
                current_end = times[i] + T;
            }
        }
    }
    
    cout << total_time << '\n';
    return 0;
}
