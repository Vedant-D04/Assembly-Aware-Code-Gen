#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    int thousands = N / 1000;
    int hundreds = (N / 100) % 10;
    int tens = (N / 10) % 10;
    int units = N % 10;

    if (thousands == hundreds && hundreds == tens || 
        hundreds == tens && tens == units || 
        thousands == hundreds && hundreds == units) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }

    return 0;
}
