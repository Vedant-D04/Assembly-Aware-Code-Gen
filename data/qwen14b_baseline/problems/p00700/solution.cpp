#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

struct Point {
    int x, y;
};

int main() {
    int N;
    cin >> N;
    
    while (N--) {
        vector<Point> path;
        Point current = {0, 0};
        path.push_back(current);
        
        int dx, dy;
        while (true) {
            cin >> dx >> dy;
            if (dx == 0 && dy == 0) break;
            current.x += dx;
            current.y += dy;
            path.push_back(current);
        }
        
        Point farthestRoom = {0, 0};
        double maxDistance = 0.0;
        
        for (const auto& room : path) {
            double distance = sqrt(room.x * room.x + room.y * room.y);
            if (distance > maxDistance || (distance == maxDistance && room.x > farthestRoom.x)) {
                maxDistance = distance;
                farthestRoom = room;
            }
        }
        
        cout << farthestRoom.x << " " << farthestRoom.y << endl;
    }
    
    return 0;
}
