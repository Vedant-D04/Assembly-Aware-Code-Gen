#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1001;
char ans[MAXN];
bool fixed[MAXN];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n, a, b, q;
    cin >> n >> a >> b >> q;
    
    memset(fixed, 0, sizeof(fixed));
    for(int i = 0; i < a; ++i){
        int pos;
        char ch;
        cin >> pos >> ch;
        ans[pos] = ch;
        fixed[pos] = true;
    }
    
    vector<pair<int, int>> hints;
    for(int i = 0; i < b; ++i){
        int start, len;
        cin >> start >> len;
        if(len == 0){
            for(auto &[s, l] : hints){
                int e1 = s + l - 1;
                int e2 = start - 1;
                if(e1 >= s && e2 >= start && e1 <= e2){
                    for(int j = 0; j < l; ++j){
                        if(!fixed[s+j] || !fixed[start+j]){
                            fixed[s+j] = true;
                            fixed[start+j] = true;
                            ans[start+j] = ans[s+j];
                        }else if(ans[s+j] != ans[start+j]){
                            cout << "?";
                            return 0;
                        }
                    }
                }
            }
            hints.clear();
        }else{
            hints.emplace_back(start, len);
        }
    }
    
    for(int i = 0; i < q; ++i){
        int pos;
        cin >> pos;
        if(fixed[pos]) cout << ans[pos];
        else cout << '?';
    }
    cout << '\n';
    return 0;
}
