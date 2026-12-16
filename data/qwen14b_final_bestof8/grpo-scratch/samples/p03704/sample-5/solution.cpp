#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

int rev(int n) {
    string s = to_string(n);
    reverse(s.begin(), s.end());
    return stoi(s);
}

int main() {
    int D;
    cin >> D;
    
    int count = 0;
    for (int N = 1; N <= 1000000000 - D; ++N) {
        if (rev(N) == N + D) {
            count++;
        }
    }
    
    cout << count << endl;
    return 0;
}
