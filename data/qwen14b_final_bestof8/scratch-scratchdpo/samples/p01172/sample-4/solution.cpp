#include <cstdio>
#include <vector>
#include <map>

using namespace std;

int main(){
    int a,b;
    while(scanf("%d %d",&a,&b)!=EOF){
        if(a==0 && b==0) break;
        vector<int> x;
        map<int,int> mp;
        int idx = 0;
        bool flag = false;
        int k=0;
        while(1){
            int t = a*10;
            int d = t/b;
            int m = t%b;
            if(m==0){
                if(flag==false){
                    printf("%d 0\n",k);
                }else{
                    printf("%d %d\n",idx-k,k);
                }
                break;
            }
            if(mp.count(m)>0){
                if(flag==false){
                    idx = mp[m];
                    flag = true;
                    k = idx;
                }
            }else{
                mp[m] = idx;
                x.push_back(d);
                idx++;
            }
            a = m;
        }
    }
    return 0;
}
