#include <iostream>

using namespace std;

int main(){
    int n;
    cin >> n;
    int hundreds = n / 100;
    int units = n % 10;
    string result = "No";
    if(hundreds == units){
        result = "Yes";
    }
    cout << result << '\n';
}
