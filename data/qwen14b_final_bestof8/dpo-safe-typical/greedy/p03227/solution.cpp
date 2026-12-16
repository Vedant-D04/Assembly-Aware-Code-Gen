#include <iostream>
using namespace std;

int main() {
    char str[4];
    cin.getline(str, 4);

    if (str[2] == '\0') {
        cout << str[0] << str[1] << '\n';
    } else {
        cout << str[2] << str[1] << str[0] << '\n';
    }

    return 0;
}
