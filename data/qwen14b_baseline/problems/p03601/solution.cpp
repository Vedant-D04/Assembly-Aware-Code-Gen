#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int A, B, C, D, E, F;
    cin >> A >> B >> C >> D >> E >> F;

    int max_density = 0;
    int best_water = 0;
    int best_sugar = 0;

    // Iterate over all possible combinations of water and sugar
    for (int water = 0; water <= F; water += 100) {
        for (int sugar = 0; sugar <= F - water; ++sugar) {
            if (sugar > E * (water / 100)) continue; // Check if sugar can dissolve in water

            int density = (sugar * 100) / (water + sugar);
            if (density > max_density) {
                max_density = density;
                best_water = water;
                best_sugar = sugar;
            }
        }
    }

    cout << best_water + best_sugar << " " << best_sugar << endl;
    return 0;
}
