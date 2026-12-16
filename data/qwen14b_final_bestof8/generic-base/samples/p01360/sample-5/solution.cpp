#include <iostream>
#include <string>

using namespace std;

int main() {
    string s;
    while (cin >> s && s != "#") {
        int n = s.size();
        int violations = 0;
        char prev = '0';
        bool left = true; // Start with left foot
        
        for (char c : s) {
            if (prev == '0' || prev == c) {
                violations++;
                left = !left; // Switch foot
            }
            prev = c;
        }
        
        cout << violations << endl;
    }
    return 0;
}
