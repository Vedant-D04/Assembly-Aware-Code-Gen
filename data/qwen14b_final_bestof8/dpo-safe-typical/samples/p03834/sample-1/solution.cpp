#include <iostream>
#include <string>
using namespace std;

int main() {
    string s(19, ' ');
    cin.read(&s[0], 19);
    s[5] = ' ';
    s[13] = ' ';
    cout << s << '\n';
}
