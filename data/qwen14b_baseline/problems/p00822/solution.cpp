#include <iostream>
#include <vector>
#include <queue>
#include <unordered_set>

using namespace std;

const int MAX_DAYS = 365;
const int GRID_SIZE = 4;
const int CLOUD_SIZE = 2;
const int DIRECTIONS = 4;
const int MAX_POSITIONS = 16;

int dx[] = {-2, -1, 1, 2};
int dy[] = {-2, -1, 1, 2};

struct State {
    int day;
    int x, y;
    vector<vector<int>> grid;
    unordered_set<int> visited;

    bool operator<(const State& other) const {
        return day > other.day;
    }
};

int encode(int x, int y) {
    return x * GRID_SIZE + y;
}

bool isValid(int x, int y) {
    return x >= 0 && x <= GRID_SIZE - CLOUD_SIZE && y >= 0 && y <= GRID_SIZE - CLOUD_SIZE;
}

bool canCoverAll(vector<vector<int>>& grid) {
    for (int i = 0; i < GRID_SIZE; ++i) {
        for (int j = 0; j < GRID_SIZE; ++j) {
            if (grid[i][j] == 0) {
                return false;
            }
        }
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int N;
        cin >> N;
        if (N == 0) break;

        vector<vector<int>> schedules(N, vector<int>(GRID_SIZE * GRID_SIZE));
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < GRID_SIZE * GRID_SIZE; ++j) {
                cin >> schedules[i][j];
            }
        }

        priority_queue<State> pq;
        vector<vector<int>> initialGrid(GRID_SIZE, vector<int>(GRID_SIZE, 0));
        initialGrid[1][1] = 1;
        initialGrid[1][2] = 1;
        initialGrid[2][1] = 1;
        initialGrid[2][2] = 1;

        pq.push({0, 1, 1, initialGrid, {encode(1, 1)}});

        while (!pq.empty()) {
            State current = pq.top();
            pq.pop();

            if (current.day == N) {
                if (canCoverAll(current.grid)) {
                    cout << "1\n";
                    goto nextDataSet;
                }
                continue;
            }

            for (int d = 0; d < DIRECTIONS; ++d) {
                int nx = current.x + dx[d];
                int ny = current.y + dy[d];

                if (isValid(nx, ny)) {
                    vector<vector<int>> newGrid = current.grid;
                    for (int i = 0; i < CLOUD_SIZE; ++i) {
                        for (int j = 0; j < CLOUD_SIZE; ++j) {
                            newGrid[nx + i][ny + j] += schedules[current.day][encode(nx + i, ny + j)];
                        }
                    }

                    int newPos = encode(nx, ny);
                    if (current.visited.find(newPos) == current.visited.end()) {
                        current.visited.insert(newPos);
                        pq.push({current.day + 1, nx, ny, newGrid, current.visited});
                        current.visited.erase(newPos);
                    }
                }
            }

            // Stay in the same position
            vector<vector<int>> newGrid = current.grid;
            for (int i = 0; i < CLOUD_SIZE; ++i) {
                for (int j = 0; j < CLOUD_SIZE; ++j) {
                    newGrid[current.x + i][current.y + j] += schedules[current.day][encode(current.x + i, current.y + j)];
                }
            }

            pq.push({current.day + 1, current.x, current.y, newGrid, current.visited});
        }

        cout << "0\n";

nextDataSet:;
    }

    return 0;
}
