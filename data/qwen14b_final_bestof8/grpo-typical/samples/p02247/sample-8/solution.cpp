#include <iostream>
using namespace std;

int main(){
    string a, b;
    cin >> a >> b;
    if (a.size() < b.size()) return 0;
    int n = a.size();
    int m = b.size();
    for (int i = 0; i <= n - m; ++i){
        bool isMatch = true;
        for (int j = 0; j < m; ++j){
            if (a[i + j] != b[j]){
                isMatch = false;
                break;
            }
        }
        if (isMatch) cout << i << '\n';
    }
}
