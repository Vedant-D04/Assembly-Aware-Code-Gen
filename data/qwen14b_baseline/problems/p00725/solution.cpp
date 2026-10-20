#include <iostream>
#include <vector>
#include <queue>
#include <tuple>

using namespace std;

const int MAX_W = 20;
const int MAX_H = 20;
const int MAX_MOVES = 10;

int dx[] = {0, 1, 0, -1};
int dy[] = {1, 0, -1, 0};

struct State {
    int x, y, dir, moves;
    State(int x, int y, int dir, int moves) : x(x), y(y), dir(dir), moves(moves) {}
};

bool bfs(vector<vector<int>>& board, int w, int h) {
    queue<State> q;
    vector<vector<vector<bool>>> visited(h, vector<vector<bool>>(w, vector<bool>(4, false)));
    
    int startX = -1, startY = -1;
    for (int i = 0; i < h; ++i) {
        for (int j = 0; j < w; ++j) {
            if (board[i][j] == 2) {
                startX = j;
                startY = i;
                break;
            }
        }
        if (startX != -1) break;
    }
    
    q.emplace(startX, startY, 0, 0);
    visited[startY][startX][0] = true;
    
    while (!q.empty()) {
        auto [x, y, dir, moves] = q.front();
        q.pop();
        
        if (moves >= MAX_MOVES) continue;
        
        if (board[y][x] == 3) return true;
        
        // Move in the current direction
        int nx = x + dx[dir];
        int ny = y + dy[dir];
        
        while (nx >= 0 && nx < w && ny >= 0 && ny < h && board[ny][nx] != 1) {
            if (visited[ny][nx][dir]) break;
            visited[ny][nx][dir] = true;
            
            if (board[ny][nx] == 3) return true;
            
            nx += dx[dir];
            ny += dy[dir];
        }
        
        // Stop at the last valid position
        nx -= dx[dir];
        ny -= dy[dir];
        
        if (!visited[ny][nx][dir]) {
            visited[ny][nx][dir] = true;
            q.emplace(nx, ny, dir, moves + 1);
        }
        
        // Try all other directions
        for (int d = 0; d < 4; ++d) {
            if (d != dir && !visited[ny][nx][d]) {
                visited[ny][nx][d] = true;
                q.emplace(nx, ny, d, moves + 1);
            }
        }
    }
    
    return false;
}

int main() {
    int w, h;
    while (cin >> w >> h) {
        if (w == 0 && h == 0) break;
        
        vector<vector<int>> board(h, vector<int>(w));
        for (int i = 0; i < h; ++i) {
            for (int j = 0; j < w; ++j) {
                cin >> board[i][j];
            }
        }
        
        if (bfs(board, w, h)) {
            cout << "1\n";
        } else {
            cout << "-1\n";
        }
    }
    return 0;
}
