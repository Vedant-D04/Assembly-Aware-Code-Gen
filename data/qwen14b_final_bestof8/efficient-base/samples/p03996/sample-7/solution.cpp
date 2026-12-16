#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    int Q;
    cin >> Q;
    vector<int> ops(Q);
    for(int &x : ops) cin >> x;

    vector<int> freq(M+1, 0);
    for(int x : ops) freq[x]++;

    for(int i=1; i<=M; ++i){
        if(freq[i] % N != 0){
            cout << "No\n";
            return 0;
        }
    }

    cout << "Yes\n";
    return 0;
}
