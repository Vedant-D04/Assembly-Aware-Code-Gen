#include<cstdio>
using namespace std;
int main(){
    int n,m;
    while(scanf("%d%d",&n,&m)!=EOF&&n!=0){
        int ta=0,ha=0,t[110],h[110];
        for(int i=0;i<n;i++) scanf("%d",t+i),ta+=t[i];
        for(int i=0;i<m;i++) scanf("%d",h+i),ha+=h[i];
        int p=-1;
        for(int i=0;i<n;i++)
            for(int j=0;j<m;j++)
                if(ta-h[i]+h[j]==ha-t[i]+t[j]){
                    if(p==-1||t[i]+h[j]<t[p]+h[q]) p=i,q=j;
                }
        if(p==-1) printf("-1\n");
        else printf("%d %d\n",t[p],h[q]);
    }
}
