#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    while (true) {
        int n;
        cin >> n;
        if (n == 0) break;

        // Initial state of the die
        vector<int> die = {1, 2, 3, 4, 5, 6}; // Top, North, West, South, East, Bottom

        for (int i = 0; i < n; ++i) {
            string command;
            cin >> command;

            if (command == "north") {
                // Rotate around the north-bottom edge
                swap(die[0], die[3]);
                swap(die[1], die[5]);
                swap(die[3], die[4]);
                swap(die[5], die[1]);
            } else if (command == "east") {
                // Rotate around the east-west edge
                swap(die[0], die[4]);
                swap(die[2], die[5]);
                swap(die[4], die[3]);
                swap(die[5], die[2]);
            } else if (command == "south") {
                // Rotate around the south-top edge
                swap(die[0], die[3]);
                swap(die[2], die[5]);
                swap(die[3], die[4]);
                swap(die[5], die[2]);
            } else if (command == "west") {
                // Rotate around the west-east edge
                swap(die[0], die[4]);
                swap(die[1], die[5]);
                swap(die[4], die[3]);
                swap(die[5], die[1]);
            }
        }

        cout << die[0] << endl;
    }

    return 0;
}
