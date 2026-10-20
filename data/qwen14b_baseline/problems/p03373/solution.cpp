#include <iostream>
#include <algorithm>

using namespace std;

int main() {
    int A, B, C, X, Y;
    cin >> A >> B >> C >> X >> Y;

    // Calculate the cost if we buy all A-pizzas and B-pizzas directly
    long long direct_cost = 1LL * X * A + 1LL * Y * B;

    // Calculate the cost if we buy as many AB-pizzas as possible
    int max_AB = min(X, Y);
    long long ab_cost = 1LL * max_AB * C;
    int remaining_X = X - max_AB;
    int remaining_Y = Y - max_AB;

    // Add the cost of any remaining A-pizzas or B-pizzas
    ab_cost += 1LL * remaining_X * A + 1LL * remaining_Y * B;

    // The minimum cost is the minimum of the direct cost and the AB-pizza cost
    long long min_cost = min(direct_cost, ab_cost);

    cout << min_cost << endl;

    return 0;
}
