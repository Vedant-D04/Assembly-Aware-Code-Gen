#include <bits/stdc++.h>
using namespace std;

int main(){
    string s;
    cin >> s;
    int n = (int)s.length();
    if(n%2==0){
        cout << "Second";
    }
    else{
        cout << "First";
    }
}
