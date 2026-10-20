#include <iostream>
using namespace std;

int main() {
    char C;
    cin >> C;
    if (C >= 'a' && C <= 'y') {
        cout << static_cast<char>(C + 1);
    } else {
        cout << "z";
    }
    return 0;
}
