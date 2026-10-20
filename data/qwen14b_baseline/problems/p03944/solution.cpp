#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int W, H, N;
    cin >> W >> H >> N;

    vector<int> x1(W + 1, 0);
    vector<int> x2(W + 1, 0);
    vector<int> y1(H + 1, 0);
    vector<int> y2(H + 1, 0);

    for (int i = 0; i < N; ++i) {
        int x, y, a;
        cin >> x >> y >> a;
        if (a == 1) {
            x1[x] = 1;
        } else if (a == 2) {
            x2[x] = 1;
        } else if (a == 3) {
            y1[y] = 1;
        } else if (a == 4) {
            y2[y] = 1;
        }
    }

    int total_area = W * H;
    int painted_area = 0;

    // Calculate painted area in x direction
    int current_painted_x = 0;
    for (int i = 0; i <= W; ++i) {
        if (x1[i]) {
            painted_area += (i - current_painted_x) * H;
            current_painted_x = i;
        }
        if (x2[i]) {
            painted_area += (W - i) * H;
            break;
        }
    }

    // Calculate painted area in y direction
    int current_painted_y = 0;
    for (int i = 0; i <= H; ++i) {
        if (y1[i]) {
            painted_area += (i - current_painted_y) * W;
            current_painted_y = i;
        }
        if (y2[i]) {
            painted_area += (H - i) * W;
            break;
        }
    }

    int white_area = total_area - painted_area;
    cout << white_area << endl;

    return 0;
}
