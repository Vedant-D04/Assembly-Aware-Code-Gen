#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int R, C;
    cin >> R >> C;
    int N;
    cin >> N;
    vector<int> A(R * C, -1);
    for(int i = 0; i < N; ++i){
        int r, c;
        long long a;
        cin >> r >> c >> a;
        --r; --c;
        A[r * C + c] = a;
    }
    bool possible = true;
    for(int i = 0; i < R - 1 && possible; ++i){
        for(int j = 0; j < C - 1 && possible; ++j){
            long long tla = A[i * C + j];
            long long tra = A[i * C + j + 1];
            long long bla = A[(i + 1) * C + j];
            long long bra = A[(i + 1) * C + j + 1];
            if(tla == -1 && tra == -1 && bla == -1 && bra == -1){
                continue;
            }else if(tla == -1 && tra == -1){
                if(bla != -1 && bra != -1){
                    if(bla + bra != tra + tla){
                        possible = false;
                    }
                }
            }else if(tla == -1 && bla == -1){
                if(tra != -1 && bra != -1){
                    if(tra + bra != tla + bla){
                        possible = false;
                    }
                }
            }else if(tla == -1 && bra == -1){
                if(tra != -1 && bla != -1){
                    if(tra + bla != tla + bra){
                        possible = false;
                    }
                }
            }else if(tra == -1 && bla == -1){
                if(tla != -1 && bra != -1){
                    if(tla + bra != tra + bla){
                        possible = false;
                    }
                }
            }else if(tra == -1 && bla == -1){
                if(tla != -1 && bra != -1){
                    if(tla + bra != tra + bla){
                        possible = false;
                    }
                }
            }else if(tra == -1 && bra == -1){
                if(tla != -1 && bla != -1){
                    if(tla + bla != tra + bra){
                        possible = false;
                    }
                }
            }else{
                if(tla + bra != tra + bla){
                    possible = false;
                }
            }
        }
    }
    if(possible){
        cout << "Yes\n";
    }else{
        cout << "No\n";
    }
}
