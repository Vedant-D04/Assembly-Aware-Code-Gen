#include <iostream>
#include <vector>
#include <string>
#include <unordered_set>

using namespace std;

struct Point {
    int x, y;
};

bool operator==(const Point& p1, const Point& p2) {
    return p1.x == p2.x && p1.y == p2.y;
}

struct PointHash {
    size_t operator()(const Point& p) const {
        return hash<int>()(p.x) ^ (hash<int>()(p.y) << 1);
    }
};

vector<Point> directions = {{0, 1}, {1, 1}, {1, 0}, {0, -1}, {-1, -1}, {-1, 0}};

Point move(Point p, char dir) {
    int idx = dir - 'a';
    return {p.x + directions[idx].x, p.y + directions[idx].y};
}

bool isSameLayout(const string& s1, const string& s2) {
    if (s1.empty() && s2.empty()) return true;
    if (s1.empty() || s2.empty()) return false;
    
    unordered_set<Point, PointHash> visited1, visited2;
    Point start1 = {0, 0}, start2 = {0, 0};
    visited1.insert(start1);
    visited2.insert(start2);
    
    Point current1 = start1, current2 = start2;
    
    for (char dir : s1) {
        current1 = move(current1, dir);
        visited1.insert(current1);
    }
    
    for (char dir : s2) {
        current2 = move(current2, dir);
        visited2.insert(current2);
    }
    
    if (visited1.size() != visited2.size()) return false;
    
    for (const auto& p : visited1) {
        if (visited2.find(p) == visited2.end()) return false;
    }
    
    return true;
}

int main() {
    int n;
    cin >> n;
    cin.ignore();
    
    while (n--) {
        string s1, s2;
        getline(cin, s1);
        getline(cin, s2);
        cin.ignore(); // Read the hyphen
        
        if (isSameLayout(s1, s2)) {
            cout << "true\n";
        } else {
            cout << "false\n";
        }
    }
    
    return 0;
}
