#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cin >> s;
    
    int count = 0;
    size_t pos = s.find("ABC");
    
    while (pos != string::npos) {
        s.replace(pos, 3, "BCA");
        count++;
        pos = s.find("ABC", pos + 1);
    }
    
    cout << count << endl;
    return 0;
}
