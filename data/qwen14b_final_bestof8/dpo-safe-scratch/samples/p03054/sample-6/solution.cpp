#include <iostream>
#include <vector>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    long long H, W, N;
    cin >> H >> W >> N;
    long long sr, sc;
    cin >> sr >> sc;
    string S, T;
    cin >> S >> T;
    vector<long long> left(N + 1, 0), right(N + 1, 0), up(N + 1, 0), down(N + 1, 0);
    for(long long i = 0; i < N; ++i){
        if(S[i] == 'L'){
            ++left[i + 1];
        }
        else if(S[i] == 'R'){
            ++right[i + 1];
        }
        else if(S[i] == 'U'){
            ++up[i + 1];
        }
        else{
            ++down[i + 1];
        }
    }
    for(long long i = 0; i < N; ++i){
        if(T[i] == 'L'){
            ++left[i + 1];
        }
        else if(T[i] == 'R'){
            ++right[i + 1];
        }
        else if(T[i] == 'U'){
            ++up[i + 1];
        }
        else{
            ++down[i + 1];
        }
    }
    for(long long i = 1; i <= N; ++i){
        left[i] += left[i - 1];
        right[i] += right[i - 1];
        up[i] += up[i - 1];
        down[i] += down[i - 1];
    }
    bool can_win = false;
    for(long long i = 0; i <= N; ++i){
        long long r = sr - up[i] + down[N - i];
        long long c = sc - left[i] + right[N - i];
        if(r < 1 || r > H || c < 1 || c > W){
            can_win = true;
            break;
        }
    }
    if(can_win){
        cout << "YES" << endl;
    }
    else{
        cout << "NO" << endl;
    }
    return 0;
}
