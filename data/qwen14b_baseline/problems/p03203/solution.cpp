#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    long long H, W, N;
    cin >> H >> W >> N;
    
    vector<pair<long long, long long>> obstacles(N);
    for(long long i = 0; i < N; ++i){
        cin >> obstacles[i].first >> obstacles[i].second;
    }
    
    // Sort obstacles by their x-coordinate, and by y-coordinate if x-coordinates are equal
    sort(obstacles.begin(), obstacles.end());
    
    long long takahashi_actions = 0;
    long long current_x = 1, current_y = 1;
    bool takahashi_turn = true;
    
    while(true){
        bool moved = false;
        
        if(takahashi_turn){
            // Takahashi's turn: try to move right
            if(current_x + 1 <= H && !binary_search(obstacles.begin(), obstacles.end(), make_pair(current_x + 1, current_y))){
                current_x++;
                takahashi_actions++;
                moved = true;
            }
        } else {
            // Aoki's turn: try to move down
            if(current_y + 1 <= W && !binary_search(obstacles.begin(), obstacles.end(), make_pair(current_x, current_y + 1))){
                current_y++;
                moved = true;
            }
        }
        
        // If neither player could move, the game ends
        if(!moved){
            break;
        }
        
        // Switch turns
        takahashi_turn = !takahashi_turn;
    }
    
    cout << takahashi_actions << "\n";
}
