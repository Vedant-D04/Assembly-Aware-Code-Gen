#include <iostream>
#include <vector>
using namespace std;

int main(){
    int n,m;
    cin >> n;
    vector<int> A(n);
    for(int &x : A) cin >> x;
    cin >> m;
    vector<int> B(m);
    for(int &x : B) cin >> x;
    
    int i=0,j=0;
    while(i<n && j<m){
        if(A[i] == B[j]){
            ++i; ++j;
        }
        else if(A[i] < B[j]){
            cout << A[i] << endl;
            ++i;
        }
        else{
            ++j;
        }
    }
    while(i<n){
        cout << A[i] << endl;
        ++i;
    }
}
