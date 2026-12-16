#include <iostream>
using namespace std;

int main(){
    string a, b;
    cin >> a >> b;
    if (a.size() < b.size()) return 0;
    const char* ta = a.data();
    const char* tb = b.data();
    size_t lena = a.size();
    size_t lenb = b.size();
    for (size_t i = 0; i <= lena - lenb; ++i) {
        bool isMatch = true;
        for (size_t j = 0; j < lenb; ++j) {
            if (ta[i + j] != tb[j]) {
                isMatch = false;
                break;
            }
        }
        if (isMatch) cout << i << '\n';
    }
}
