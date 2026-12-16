#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1005;
char s[MAXN];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n,a,b,q;
    cin >> n >> a >> b >> q;
    
    vector<pair<int,char>> pos;
    vector<pair<int,int>> dup;
    
    for(int i=0;i<a;i++){
        int x;
        char c;
        cin >> x >> c;
        pos.emplace_back(x,c);
    }
    
    for(int i=0;i<b;i++){
        int y,h;
        cin >> y >> h;
        dup.emplace_back(y,h);
    }
    
    for(int i=0;i<q;i++){
        int z;
        cin >> z;
        bool found = false;
        for(auto& p : pos){
            if(p.first == z){
                cout << p.second;
                found = true;
                break;
            }
        }
        if(!found){
            for(auto& d : dup){
                if(d.first <= z && z < d.first + (d.second ? d.first - d.second : n - d.first + 1)){
                    int offset = z - d.first;
                    int other = d.second + offset;
                    if(other > 0 && other <= n){
                        bool found2 = false;
                        for(auto& p : pos){
                            if(p.first == other){
                                cout << p.second;
                                found2 = true;
                                break;
                            }
                        }
                        if(!found2){
                            cout << "?";
                        }
                    }else{
                        cout << "?";
                    }
                    found = true;
                    break;
                }
            }
        }
        if(!found){
            cout << "?";
        }
    }
    cout << "\n";
}
