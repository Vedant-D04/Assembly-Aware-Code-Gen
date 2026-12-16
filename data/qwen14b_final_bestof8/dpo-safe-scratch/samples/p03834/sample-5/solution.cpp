#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cin >> s;
    // Replace the commas with spaces
    s[5] = ' ';
    s[13] = ' ';
    cout << s << endl;
    return 0;
}
