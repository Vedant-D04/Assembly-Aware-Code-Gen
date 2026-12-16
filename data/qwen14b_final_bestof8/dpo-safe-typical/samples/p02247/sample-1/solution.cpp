#include <iostream>
using namespace std;

int main(){
    char a[1000], b[1000];
    int len_a, len_b;
    cin >> a >> b;
    len_a = strlen(a);
    len_b = strlen(b);
    if (len_a < len_b) return 0;
    
    for (int i = 0; i <= len_a - len_b; i++) {
        int j = 0;
        while (j < len_b && a[i + j] == b[j]) j++;
        if (j == len_b) cout << i << '\n';
    }
}
