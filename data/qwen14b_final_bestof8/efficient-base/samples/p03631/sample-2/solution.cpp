#include <iostream>
using namespace std;

int main(){
    int n;
    cin >> n;
    int hundreds = n / 100;
    int units = n % 10;
    if(hundreds == units){
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }
    return 0;
}
