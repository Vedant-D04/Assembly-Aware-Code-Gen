#include <iostream>
#include <string>
using namespace std;

int main() {
    int n;
    cin >> n;
    while (n--) {
        string s;
        cin.ignore();
        getline(cin, s);
        for (size_t i = 0; i < s.size(); ++i) {
            if (s[i] == 'H' && i + 6 <= s.size() && s.substr(i, 6) == "Hoshino") {
                s.replace(i, 6, "Hoshina");
                i += 5; // Skip the replaced part
            }
        }
        cout << s << endl;
    }
    return 0;
}
