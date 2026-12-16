#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    cin >> n;
    vector<int> a(n);
    for(int i=0;i<n;i++){
        cin >> a[i];
    }
    vector<int> medians;
    for(int l=0;l<n;l++){
        vector<int> temp;
        for(int r=l;r<n;r++){
            temp.push_back(a[r]);
            sort(temp.begin(), temp.end());
            medians.push_back(temp[temp.size()/2]);
        }
    }
    sort(medians.begin(), medians.end());
    cout << medians[medians.size()/2] << "\n";
}
