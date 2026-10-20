#include <iostream>
using namespace std;

void call(int n) {
    int i = 1;
    while (i <= n) {
        int x = i;
        bool printed = false;
        
        if (x % 3 == 0) {
            cout << " " << i;
            printed = true;
        }
        
        while (x) {
            if (x % 10 == 3) {
                if (!printed) {
                    cout << " " << i;
                    printed = true;
                }
                break;
            }
            x /= 10;
        }
        
        ++i;
    }
    
    cout << endl;
}

int main() {
    int n;
    cin >> n;
    call(n);
    return 0;
}
