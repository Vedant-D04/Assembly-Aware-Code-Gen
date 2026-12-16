#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    unordered_set<long long> S;
    int q;
    cin >> q;

    while(q--){
        int op;
        long long x;
        cin >> op >> x;

        if(op == 0){
            auto res = S.insert(x);
            cout << S.size() << '\n';
        }
        else{
            cout << (S.find(x) != S.end()) << '\n';
        }
    }

    return 0;
}
