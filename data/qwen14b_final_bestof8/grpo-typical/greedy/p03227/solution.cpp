#include <iostream>
#include <string>
using namespace std;

int main() {
    string str;
    cin >> str;
    if (str.length() == 2) {
        cout << str << '\n';
    } else {
        cout << str[2] << str[1] << str[0] << '\n';
    }
    return 0;
}
