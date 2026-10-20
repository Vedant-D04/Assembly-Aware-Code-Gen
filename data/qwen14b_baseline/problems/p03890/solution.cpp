#include <iostream>
#include <vector>

using namespace std;

int main() {
    int N;
    cin >> N;
    int total_stones = 1 << N; // 2^N
    vector<int> stones(total_stones);

    for (int i = 0; i < total_stones; ++i) {
        cin >> stones[i];
    }

    while (total_stones > 1) {
        for (int i = 0; i < total_stones / 2; ++i) {
            if (stones[2 * i] > stones[2 * i + 1]) {
                stones[i] = stones[2 * i] - stones[2 * i + 1];
            } else {
                stones[i] = stones[2 * i + 1] - stones[2 * i];
            }
        }
        total_stones /= 2;
    }

    cout << stones[0] << endl;
    return 0;
}
