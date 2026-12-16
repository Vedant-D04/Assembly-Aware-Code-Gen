#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main(){
    int N;
    cin >> N;
    string S;
    cin >> S;
    int total = 1 << (2 * N);
    int count = 0;
    for(int i = 0; i < total; i++){
        string red = "", blue = "";
        for(int j = 0; j < 2 * N; j++){
            if(i & (1 << j)){
                red += S[j];
            }
            else{
                blue += S[j];
            }
        }
        if(red == string(blue.rbegin(), blue.rend())){
            count++;
        }
    }
    cout << count;
}
