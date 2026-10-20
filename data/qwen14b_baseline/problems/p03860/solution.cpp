#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cin >> s; // Read the word "AtCoder"
    char firstChar;
    cin >> firstChar; // Read the first character of the contest name
    cin >> s; // Read the word "Contest"
    
    // The abbreviation is "A" + the first character of the contest name + "C"
    cout << "A" << firstChar << "C" << endl;
    
    return 0;
}
