#include <iostream>
using namespace std;

int main() {
    int X;
    cin >> X;

    // Prices of the items
    const int prices[] = {100, 101, 102, 103, 104, 105};

    // Check all combinations of items
    for (int riceballs = 0; riceballs <= 1000000; ++riceballs) {
        for (int sandwiches = 0; sandwiches <= 1000000; ++sandwiches) {
            for (int cookies = 0; cookies <= 1000000; ++cookies) {
                for (int cakes = 0; cakes <= 1000000; ++cakes) {
                    for (int candies = 0; candies <= 1000000; ++candies) {
                        for (int computers = 0; computers <= 1000000; ++computers) {
                            int total_cost = riceballs * prices[0] + 
                                              sandwiches * prices[1] + 
                                              cookies * prices[2] + 
                                              cakes * prices[3] + 
                                              candies * prices[4] + 
                                              computers * prices[5];
                            if (total_cost == X) {
                                cout << 1 << endl;
                                return 0;
                            }
                        }
                    }
                }
            }
        }
    }

    cout << 0 << endl;
    return 0;
}
