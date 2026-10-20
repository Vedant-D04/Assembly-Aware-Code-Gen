#include <iostream>
using namespace std;

int main() {
    int n, p;
    while (cin >> n >> p) {
        if (n == 0 && p == 0) break;
        
        int current = 0;
        int pebbles_in_hand = 0;
        
        for (int i = 0; i < p; ++i) {
            pebbles_in_hand++;
            current = (current + 1) % n;
        }
        
        cout << current << endl;
    }
    return 0;
}
