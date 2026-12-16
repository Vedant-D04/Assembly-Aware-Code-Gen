#include <bits/stdc++.h>
using namespace std;

int main(){
    int n,k;
    while(cin>>n>>k){
        if(n==0&&k==0)break;
        vector<int>blood(k);
        for(int i=0;i<k;i++){
            cin>>blood[i];
        }
        vector<vector<int>>vampire(n,vector<int>(k));
        for(int i=0;i<n;i++){
            for(int j=0;j<k;j++){
                cin>>vampire[i][j];
            }
        }
        bool flag=true;
        for(int i=0;i<k;i++){
            int sum=0;
            for(int j=0;j<n;j++){
                sum+=vampire[j][i];
            }
            if(sum>blood[i]){
                flag=false;
                break;
            }
        }
        if(flag){
            cout<<"Yes"<<endl;
        }else{
            cout<<"No"<<endl;
        }
    }
}
