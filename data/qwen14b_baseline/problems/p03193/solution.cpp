#include <iostream>
#include <vector>

using namespace std;

int main() {
    int N;
    long long H, W;
    cin >> N >> H >> W;

    int count = 0;

    for (int i = 0; i < N; ++i) {
        long long A, B;
        cin >> A >> B;

        // Check if we can cut the material to get H x W
        if ((A >= H && B >= W) || (A >= W && B >= H)) {
            count++;
        }
    }

    cout << count << endl;

    return 0;
}
