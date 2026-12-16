#include<cstdio>
int p[10000],n=0;
bool np[10001];
void init(){
    for(int i=2;i<=10000;i++){
        if(!np[i])p[n++]=i;
        for(int j=0;j<n&&p[j]*i<=10000;j++){
            np[p[j]*i]=true;
            if(i%p[j]==0)break;
        }
    }
}
int main(){
    init();
    int x;
    while(scanf("%d",&x),x){
        int ans=0;
        for(int i=0;i<n;i++){
            int s=0;
            for(int j=i;j<n;j++){
                s+=p[j];
                if(s==x){ans++;break;}
                else if(s>x)break;
            }
        }
        printf("%d\n",ans);
    }
}
