#include <iostream>
#include <string>
using namespace std;

int main() {
    string str;
    cin >> str;

    if (str.length() == 3) {
        reverse(str.begin(), str.end());
    }

    cout << str << endl;

    return 0;
}
