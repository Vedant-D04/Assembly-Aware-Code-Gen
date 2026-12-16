#include <iostream>
#include <string>
using namespace std;

int main() {
    string str;
    cin >> str;
    
    if (str.length() == 3) {
        cout << str[2] << str[1] << str[0];
    } else {
        cout << str;
    }
    cout << '\n';
    
    return 0;
}
