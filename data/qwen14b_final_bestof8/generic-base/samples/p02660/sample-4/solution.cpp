#include <iostream>
#include <cmath>

using namespace std;

int main() {
    long long N;
    cin >> N;
    
    int count = 0;
    for (long long i = 2; i * i <= N; ++i) {
        if (N % i == 0) {
            ++count;
            while (N % i == 0) {
                N /= i;
            }
        }
    }
    if (N > 1) {
        ++count;
    }
    
    cout << count << endl;
    return 0;
}
