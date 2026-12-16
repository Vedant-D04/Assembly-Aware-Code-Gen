#include <iostream>
#include <array>

using namespace std;

int main() {
    int n, k;
    while (true) {
        cin >> n >> k;
        if (n == 0 && k == 0) break;

        array<int, 100> fridge;
        array<array<int, 100>, 100> requirements;

        // Read the available blood types in the fridge
        for (int i = 0; i < k; ++i) {
            cin >> fridge[i];
        }

        // Read the requirements for each vampire
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < k; ++j) {
                cin >> requirements[i][j];
            }
        }

        // Subtract the requirements from the available blood types
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < k; ++j) {
                fridge[j] -= requirements[i][j];
            }
        }

        // Check if any blood type is negative
        bool canPrepare = true;
        for (int i = 0; i < k; ++i) {
            if (fridge[i] < 0) {
                canPrepare = false;
                break;
            }
        }

        cout << (canPrepare ? "Yes" : "No") << '\n';
    }
    return 0;
}
