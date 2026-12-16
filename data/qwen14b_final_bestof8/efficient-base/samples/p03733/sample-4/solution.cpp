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
    for(auto &time : times){
        cin >> time;
    }

    long long total_time = 0;
    for(int i = 0; i < N; ++i){
        if(i == 0){
            total_time += T;
        }else{
            long long gap = times[i] - times[i-1];
            if(gap >= T){
                total_time += T;
            }else{
                total_time += T - gap;
            }
        }
    }

    cout << total_time << '\n';
    return 0;
}
