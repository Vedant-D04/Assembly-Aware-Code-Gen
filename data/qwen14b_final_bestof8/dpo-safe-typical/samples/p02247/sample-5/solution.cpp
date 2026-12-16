#include <iostream>
#include <string>
using namespace std;

int main(){
    string a, b;
    cin >> a >> b;
    if (a.size() < b.size()) return 0;
    
    int n = a.size();
    int m = b.size();
    int i = 0;
    
    while (i <= n - m) {
        bool isMatch = true;
        for (int j = 0; j < m && isMatch; ++j) {
            isMatch = a[i + j] == b[j];
        }
        if (isMatch) cout << i << '\n';
        ++i;
    }
}
