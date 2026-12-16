#include <bits/stdc++.h>
using namespace std;

void insert(set<int>& S, int x) {
    S.insert(x);
    cout << S.size() << '\n';
}

void find(set<int>& S, int x) {
    cout << (S.count(x) ? 1 : 0) << '\n';
}

void del(set<int>& S, int x) {
    S.erase(x);
}

void dump(const set<int>& S, int L, int R) {
    auto itr = S.lower_bound(L);
    while (itr != S.end() && *itr <= R) {
        cout << *itr << '\n';
        ++itr;
    }
}

int main(){
    set<int> S;
    int q;
    cin >> q;
    for (int i = 0; i < q; i++){
        int t;
        cin >> t;
        if (t == 0){
            int x;
            cin >> x;
            insert(S, x);
        } else if (t == 1){
            int x;
            cin >> x;
            find(S, x);
        } else if (t == 2){
            int x;
            cin >> x;
            del(S, x);
        } else if (t == 3){
            int L, R;
            cin >> L >> R;
            dump(S, L, R);
        }
    }
}
