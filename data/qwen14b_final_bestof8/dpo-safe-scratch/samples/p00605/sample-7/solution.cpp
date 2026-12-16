#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N,K;
    while(cin >> N >> K){
        if(N==0 && K==0) break;
        vector<int> S(K);
        for(int i=0;i<K;++i) cin >> S[i];
        vector<vector<int>> B(N,vector<int>(K));
        for(int i=0;i<N;++i) for(int j=0;j<K;++j) cin >> B[i][j];
        bool flag = true;
        auto check = [&](){
            vector<int> temp(K);
            for(int i=0;i<N;++i){
                for(int j=0;j<K;++j) temp[j] += B[i][j];
            }
            for(int i=0;i<K;++i){
                if(temp[i] > S[i]) return false;
            }
            return true;
        };
        if(!check()){
            cout << "No\n";
            continue;
        }
        for(int i=0;i<(1<<N);++i){
            vector<int> temp(K,0);
            for(int j=0;j<N;++j){
                if(i&(1<<j)){
                    for(int k=0;k<K;++k) temp[k] += B[j][k];
                }
            }
            bool valid = true;
            for(int j=0;j<K;++j){
                if(temp[j] > S[j]){
                    valid = false;
                    break;
                }
            }
            if(valid){
                cout << "Yes\n";
                flag = false;
                break;
            }
        }
        if(flag) cout << "No\n";
    }
    return 0;
}
