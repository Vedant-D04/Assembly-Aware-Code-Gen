#include <iostream>
using namespace std;

int main() {
    int x;
    int caseNumber = 0;

    while (cin >> x) {
        if (x == 0) {
            break;
        }
        caseNumber++;
        cout << "Case " << caseNumber << ": " << x << endl;
    }

    return 0;
}
