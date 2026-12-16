#include <iostream>
using namespace std;

int main() {
    int M;
    cin >> M;
    cout << (24 - M + 24 * 30) % 24 << '\n';
    return 0;
}
