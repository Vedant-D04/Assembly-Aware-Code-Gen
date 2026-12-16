#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int64_t R,C;
    cin >> R >> C;
    int64_t N;
    cin >> N;
    vector<vector<int64_t>> values(R+1,vector<int64_t>(C+1,-1));
    for(int64_t i=0;i<N;i++){
        int64_t r,c,v;
        cin >> r >> c >> v;
        values[r][c]=v;
    }
    for(int64_t r=1;r<=R-1;r++){
        for(int64_t c=1;c<=C-1;c++){
            if(values[r][c]==-1){
                if(values[r+1][c+1]==-1 && values[r+1][c]!=-1 && values[r][c+1]!=-1){
                    values[r][c]=values[r+1][c+1]-values[r+1][c]-values[r][c+1];
                }else if(values[r+1][c+1]!=-1 && values[r+1][c]==-1 && values[r][c+1]!=-1){
                    values[r+1][c]=values[r+1][c+1]-values[r][c]-values[r][c+1];
                }else if(values[r+1][c+1]!=-1 && values[r+1][c]!=-1 && values[r][c+1]==-1){
                    values[r][c+1]=values[r+1][c+1]-values[r+1][c]-values[r][c];
                }
            }
        }
    }
    for(int64_t r=1;r<=R-1;r++){
        for(int64_t c=1;c<=C-1;c++){
            if(values[r][c]==-1){
                continue;
            }
            if(values[r+1][c+1]==-1){
                values[r+1][c+1]=values[r+1][c]+values[r][c+1]-values[r][c];
            }
            if(values[r+1][c+1]!=values[r+1][c]+values[r][c+1]-values[r][c]){
                cout << "No" << endl;
                return 0;
            }
        }
    }
    for(int64_t r=1;r<=R;r++){
        for(int64_t c=1;c<=C;c++){
            if(values[r][c]<0){
                cout << "No" << endl;
                return 0;
            }
        }
    }
    cout << "Yes" << endl;
}
