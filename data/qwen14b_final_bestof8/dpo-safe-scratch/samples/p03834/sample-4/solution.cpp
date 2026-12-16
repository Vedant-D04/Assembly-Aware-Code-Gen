#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cin >> s;
    // Replace the commas with spaces
    for(char &c : s) {
        if(c == ',') {
            c = ' ';
        }
    }
    cout << s << endl;
    return 0;
}
