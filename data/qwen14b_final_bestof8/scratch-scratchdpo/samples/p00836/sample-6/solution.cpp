#include<cstdio>
int n,t;
bool f[10001];
int p[10001],pc=0;
int main(){
    for(int i=2;i<=10000;i++){
        if(f[i]==false){
            p[pc++]=i;
            for(int j=i*2;j<=10000;j+=i)f[j]=true;
        }
    }
    while(scanf("%d",&n)!=EOF&&n!=0){
        t=0;
        for(int i=0;i<pc;i++){
            int s=0;
            for(int j=i;j<pc&&s<n;j++)
                s+=p[j];
            if(s==n)t++;
        }
        printf("%d\n",t);
    }
}
