#include <iostream>
#include <string>
using namespace std;

int main() {
    char s[20];
    cin >> s;
    s[5] = ' ';
    s[13] = ' ';
    cout << s << '\n';
}
