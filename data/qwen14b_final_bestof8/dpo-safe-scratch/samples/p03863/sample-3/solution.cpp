#include <iostream>
#include <string>
using namespace std;

int main(){
    string s;
    cin >> s;
    
    int n = s.size();
    
    // The key observation here is that the game can be reduced to checking the parity of the length of the string.
    // If the length of the string is even, then the second player (Aoki) has a winning strategy.
    // If the length of the string is odd, then the first player (Takahashi) has a winning strategy.
    if(n % 2 == 0){
        cout << "Second" << endl;
    }else{
        cout << "First" << endl;
    }
    
    return 0;
}
