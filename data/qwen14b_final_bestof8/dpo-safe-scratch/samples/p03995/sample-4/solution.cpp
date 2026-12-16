#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int R, C;
    cin >> R >> C;
    int N;
    cin >> N;
    
    vector<vector<int>> grid(R+1, vector<int>(C+1, -1));
    
    for(int i = 0; i < N; ++i){
        int r, c, a;
        cin >> r >> c >> a;
        grid[r][c] = a;
    }
    
    bool ok = true;
    
    for(int r = 1; r <= R-1; ++r){
        for(int c = 1; c <= C-1; ++c){
            int tl = grid[r][c];
            int tr = grid[r][c+1];
            int bl = grid[r+1][c];
            int br = grid[r+1][c+1];
            
            if(tl == -1){
                if(bl != -1 && br != -1 && tr != -1){
                    tl = bl + br - tr;
                } else if(bl != -1 && tr != -1 && br == -1){
                    br = tl + tr - bl;
                } else if(bl != -1 && br != -1 && tr == -1){
                    tr = tl + br - bl;
                } else if(tr != -1 && br != -1 && bl == -1){
                    bl = tl + br - tr;
                } else if(bl == -1 && tr == -1 && br != -1){
                    tl = br - tr;
                } else if(bl == -1 && br == -1 && tr != -1){
                    tl = tr - br;
                } else if(tr == -1 && br == -1 && bl != -1){
                    tl = bl;
                }
                
                if(tl < 0){
                    ok = false;
                }
                
                grid[r][c] = tl;
            }
            
            if(ok == false){
                break;
            }
            
            if(tr == -1){
                if(tl != -1 && bl != -1 && br != -1){
                    tr = tl + br - bl;
                } else if(tl != -1 && br != -1 && bl == -1){
                    bl = tl + br - tr;
                } else if(tl != -1 && bl != -1 && br == -1){
                    br = tl + bl - tr;
                } else if(bl != -1 && br != -1 && tl == -1){
                    tl = tr + br - bl;
                } else if(tl == -1 && bl == -1 && br != -1){
                    tr = br;
                } else if(tl == -1 && br == -1 && bl != -1){
                    tr = bl;
                } else if(bl == -1 && br == -1 && tl != -1){
                    tr = tl;
                }
                
                if(tr < 0){
                    ok = false;
                }
                
                grid[r][c+1] = tr;
            }
            
            if(ok == false){
                break;
            }
            
            if(bl == -1){
                if(tl != -1 && tr != -1 && br != -1){
                    bl = tl + br - tr;
                } else if(tl != -1 && br != -1 && tr == -1){
                    tr = tl + br - bl;
                } else if(tl != -1 && tr != -1 && br == -1){
                    br = tl + tr - bl;
                } else if(tr != -1 && br != -1 && tl == -1){
                    tl = bl + br - tr;
                } else if(tl == -1 && tr == -1 && br != -1){
                    bl = br;
                } else if(tl == -1 && br == -1 && tr != -1){
                    bl = tr;
                } else if(tr == -1 && br == -1 && tl != -1){
                    bl = tl;
                }
                
                if(bl < 0){
                    ok = false;
                }
                
                grid[r+1][c] = bl;
            }
            
            if(ok == false){
                break;
            }
            
            if(br == -1){
                if(tl != -1 && tr != -1 && bl != -1){
                    br = tl + tr - bl;
                } else if(tl != -1 && bl != -1 && tr == -1){
                    tr = bl + br - tl;
                } else if(tl != -1 && bl != -1 && tr == -1){
                    tr = bl + br - tl;
                } else if(bl != -1 && tr != -1 && tl == -1){
                    tl = br + bl - tr;
                } else if(tl == -1 && tr == -1 && bl != -1){
                    br = bl;
                } else if(tl == -1 && bl == -1 && tr != -1){
                    br = tr;
                } else if(bl == -1 && tr == -1 && tl != -1){
                    br = tl;
                }
                
                if(br < 0){
                    ok = false;
                }
                
                grid[r+1][c+1] = br;
            }
            
            if(ok == false){
                break;
            }
            
            if(tl + br != tr + bl){
                ok = false;
                break;
            }
        }
        
        if(ok == false){
            break;
        }
    }
    
    if(ok){
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    
    return 0;
}
