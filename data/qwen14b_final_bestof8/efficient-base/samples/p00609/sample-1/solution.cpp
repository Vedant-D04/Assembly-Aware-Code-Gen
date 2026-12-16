#include <cstdio>
#include <vector>
#include <algorithm>

using namespace std;

struct Point {
    int x, y;
};

bool compareX(const Point &a, const Point &b) {
    return a.x < b.x;
}

bool compareY(const Point &a, const Point &b) {
    return a.y < b.y;
}

int main() {
    int AN, BN, R;
    while (scanf("%d %d %d", &AN, &BN, &R) != EOF) {
        if (AN == 0 && BN == 0) break;
        
        vector<Point> planes(AN);
        vector<Point> bullets(BN);
        
        for (int i = 0; i < AN; ++i) {
            scanf("%d %d", &planes[i].x, &planes[i].y);
        }
        
        for (int i = 0; i < BN; ++i) {
            scanf("%d %d", &bullets[i].x, &bullets[i].y);
        }
        
        sort(planes.begin(), planes.end(), compareX);
        sort(bullets.begin(), bullets.end(), compareX);
        
        long long totalPower = 0;
        
        for (int i = 0; i < AN; ++i) {
            int count = 0;
            int left = 0, right = BN - 1;
            
            while (left <= right) {
                int mid = left + (right - left) / 2;
                int distX = abs(planes[i].x - bullets[mid].x);
                int maxDistY = R * 2;
                
                if (distX <= maxDistY) {
                    int lowerY = planes[i].y - maxDistY;
                    int upperY = planes[i].y + maxDistY;
                    
                    int j = mid;
                    while (j >= 0 && bullets[j].y >= lowerY) --j;
                    int start = j + 1;
                    
                    j = mid;
                    while (j < BN && bullets[j].y <= upperY) ++j;
                    int end = j - 1;
                    
                    count += (end - start + 1);
                    break;
                } else if (bullets[mid].x < planes[i].x) {
                    left = mid + 1;
                } else {
                    right = mid - 1;
                }
            }
            
            totalPower += count;
        }
        
        printf("%lld\n", totalPower);
    }
    
    return 0;
}
