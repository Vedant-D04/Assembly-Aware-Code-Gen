#include <iostream>
using namespace std;

int main() {
    int N;
    cin >> N;
    
    // Convert the number to a string to easily check consecutive digits
    string str = to_string(N);
    
    // Check for three or more consecutive same digits
    if (str[0] == str[1] && str[1] == str[2]) {
        cout << "Yes";
    } else if (str[1] == str[2] && str[2] == str[3]) {
        cout << "Yes";
    } else {
        cout << "No";
    }
    
    return 0;
}
