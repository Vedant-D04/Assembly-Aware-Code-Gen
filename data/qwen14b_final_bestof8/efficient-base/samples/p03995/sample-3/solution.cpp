#include <iostream>
#include <vector>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int R, C, N;
    cin >> R >> C >> N;
    
    vector<int> a(R * C, -1);
    
    for(int i = 0; i < N; ++i){
        int r, c, val;
        cin >> r >> c >> val;
        a[(r-1)*C + (c-1)] = val;
    }
    
    bool possible = true;
    
    for(int i = 0; i < R-1 && possible; ++i){
        for(int j = 0; j < C-1 && possible; ++j){
            int tl = a[i*C + j];
            int tr = a[i*C + j+1];
            int bl = a[(i+1)*C + j];
            int br = a[(i+1)*C + j+1];
            
            if(tl == -1 && tr == -1 && bl == -1 && br == -1){
                continue;
            }else if(tl == -1){
                if(tr + bl == br){
                    a[i*C + j] = tr + bl - br;
                }else{
                    possible = false;
                }
            }else if(tr == -1){
                if(tl + bl == br){
                    a[i*C + j+1] = tl + bl - br;
                }else{
                    possible = false;
                }
            }else if(bl == -1){
                if(tl + tr == br){
                    a[(i+1)*C + j] = tl + tr - br;
                }else{
                    possible = false;
                }
            }else if(br == -1){
                if(tl + tr == bl){
                    a[(i+1)*C + j+1] = tl + tr - bl;
                }else{
                    possible = false;
                }
            }else{
                if(tl + br != tr + bl){
                    possible = false;
                }
            }
        }
    }
    
    if(possible){
        for(int i = 0; i < R * C && possible; ++i){
            if(a[i] == -1){
                a[i] = 0;
            }
            if(a[i] < 0){
                possible = false;
            }
        }
    }
    
    cout << (possible ? "Yes\n" : "No\n");
}
