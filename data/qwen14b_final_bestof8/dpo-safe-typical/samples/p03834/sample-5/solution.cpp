#include <iostream>
#include <string>
using namespace std;

int main() {
    char s[20];
    cin.getline(s, 20);
    s[5] = ' ';
    s[13] = ' ';
    cout << s << '\n';
}
