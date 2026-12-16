#include <iostream>
#include <vector>

using namespace std;

int rev(int n) {
    int r = 0;
    while (n > 0) {
        r = r * 10 + n % 10;
        n /= 10;
    }
    return r;
}

int main() {
    int D;
    cin >> D;
    
    int count = 0;
    for (int i = 1; i < 1000000000; ++i) {
        if (rev(i) == i + D) {
            ++count;
        }
    }
    
    cout << count << endl;
    return 0;
}
