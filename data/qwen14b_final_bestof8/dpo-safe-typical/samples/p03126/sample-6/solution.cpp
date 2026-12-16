#include <iostream>
#include <bitset>
#include <vector>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    bitset<30> all_liked((1LL << m) - 1); // Initially, assume all foods are liked

    for (int i = 0; i < n; ++i) {
        int k;
        cin >> k;
        bitset<30> liked(0);
        for (int j = 0; j < k; ++j) {
            int food;
            cin >> food;
            liked[food - 1] = true;
        }
        all_liked &= liked; // Update the bitmask to include only foods liked by all
    }

    int c = all_liked.count(); // Count the number of foods liked by all

    cout << c << '\n';

    return 0;
}
