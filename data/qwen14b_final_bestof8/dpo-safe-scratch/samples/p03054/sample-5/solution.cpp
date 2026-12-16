#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    long long H, W, N;
    cin >> H >> W >> N;
    
    long long sr, sc;
    cin >> sr >> sc;
    
    string S, T;
    cin >> S >> T;
    
    for(long long i = 0; i < N; ++i){
        // Determine Takahashi's optimal move
        vector<pair<long long, long long>> takashi_moves;
        if(S[i] == 'L' && sc > 1){
            takashi_moves.emplace_back(sr, sc - 1);
        }
        if(S[i] == 'R' && sc < W){
            takashi_moves.emplace_back(sr, sc + 1);
        }
        if(S[i] == 'U' && sr > 1){
            takashi_moves.emplace_back(sr - 1, sc);
        }
        if(S[i] == 'D' && sr < H){
            takashi_moves.emplace_back(sr + 1, sc);
        }
        
        // Determine Aoki's optimal move
        vector<pair<long long, long long>> aoki_moves;
        if(T[i] == 'L' && sc > 1){
            aoki_moves.emplace_back(sr, sc - 1);
        }
        if(T[i] == 'R' && sc < W){
            aoki_moves.emplace_back(sr, sc + 1);
        }
        if(T[i] == 'U' && sr > 1){
            aoki_moves.emplace_back(sr - 1, sc);
        }
        if(T[i] == 'D' && sr < H){
            aoki_moves.emplace_back(sr + 1, sc);
        }
        
        // Choose the optimal move for Takahashi
        bool removed_by_takahashi = false;
        for(auto &move : takashi_moves){
            bool aoki_can_save = false;
            for(auto &aoki_move : aoki_moves){
                if(move == aoki_move){
                    aoki_can_save = true;
                    break;
                }
            }
            if(!aoki_can_save){
                removed_by_takahashi = true;
                break;
            }
        }
        
        if(removed_by_takahashi){
            cout << "NO";
            return 0;
        }
        
        // If Takahashi cannot remove, Aoki will try to save
        // Find a move that keeps the piece on the grid
        bool piece_stays = false;
        for(auto &move : aoki_moves){
            if(move.first >= 1 && move.first <= H && move.second >= 1 && move.second <= W){
                sr = move.first;
                sc = move.second;
                piece_stays = true;
                break;
            }
        }
        
        if(!piece_stays){
            cout << "NO";
            return 0;
        }
    }
    
    cout << "YES";
    return 0;
}
