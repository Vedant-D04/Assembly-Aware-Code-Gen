#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    string input;
    while (getline(cin, input)) {
        if (input == "#") break;
        
        vector<int> directions(input.begin(), input.end());
        int violations = 0;
        
        // Check for natural footstep style violation
        for (size_t i = 0; i < directions.size(); ++i) {
            if ((directions[i] % 2 == 0 && directions[(i + 1) % directions.size()] % 2 != 0) ||
                (directions[i] % 2 != 0 && directions[(i + 1) % directions.size()] % 2 == 0)) {
                violations++;
            }
        }
        
        cout << violations << endl;
    }
    
    return 0;
}
