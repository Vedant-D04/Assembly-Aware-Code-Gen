#include <iostream>
#include <string>
using namespace std;

int main() {
    string str; cin >> str;
    if (str.length() == 3) {
        swap(str[0], str[2]);
    }
    cout << str << '\n';
    return 0;
}
