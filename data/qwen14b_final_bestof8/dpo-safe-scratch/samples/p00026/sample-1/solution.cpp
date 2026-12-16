#include <bits/stdc++.h>
using namespace std;

int main(){
    int dx[] = {0, 0, 0, -1, 1, -1, -1, 1, 1};
    int dy[] = {0, -1, 1, 0, 0, -1, 1, -1, 1};
    vector<vector<int>> grid(10, vector<int>(10));
    int cnt = 100;
    int maxd = 0;
    string s;
    while(getline(cin, s)){
        int comma = s.find(',');
        int x = stoi(s.substr(0, comma));
        s.erase(0, comma+1);
        comma = s.find(',');
        int y = stoi(s.substr(0, comma));
        s.erase(0, comma+1);
        int size = stoi(s);
        for(int k=0; k<9; k++){
            int nx = x + dx[k];
            int ny = y + dy[k];
            if(nx >= 0 && nx < 10 && ny >= 0 && ny < 10){
                int d = min(3-size, k);
                grid[nx][ny] += (size-d);
                maxd = max(maxd, grid[nx][ny]);
                if(grid[nx][ny] == 0) cnt--;
            }
        }
    }
    cout << cnt << endl;
    cout << maxd << endl;
}
