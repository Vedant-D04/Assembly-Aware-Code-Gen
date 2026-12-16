#include<cstdio>
int n,k,a[100][100],b[100];
int main(){
    while(scanf("%d%d",&n,&k),n||k){
        for(int i=0;i<k;++i)scanf("%d",b+i);
        int f=1;
        for(int i=0;i<n;++i){
            for(int j=0;j<k;++j)scanf("%d",a[i]+j);
            int s=0;
            for(int j=0;j<k;++j)s+=a[i][j];
            if(s>b[0]||s>b[1]||s>b[2]||s>b[3]||s>b[4])f=0;
            for(int j=0;j<k;++j)b[j]-=a[i][j];
        }
        for(int i=0;i<k;++i)if(b[i]<0)f=0;
        puts(f?"Yes":"No");
    }
}
