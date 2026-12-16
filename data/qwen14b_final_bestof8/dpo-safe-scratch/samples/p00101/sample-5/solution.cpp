#include <iostream>
#include <string>
using namespace std;

int main() {
    int n;
    cin >> n;
    cin.ignore(); // to ignore the newline character after reading n
    while(n--) {
        string line;
        getline(cin, line);
        size_t pos = line.find("Hoshino");
        while(pos != string::npos) {
            line.replace(pos, 6, "Hoshina");
            pos = line.find("Hoshino", pos + 6); // move past the replaced text
        }
        cout << line << endl;
    }
    return 0;
}
