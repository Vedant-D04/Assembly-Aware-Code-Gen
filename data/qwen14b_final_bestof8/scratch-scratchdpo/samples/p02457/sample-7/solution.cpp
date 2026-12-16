#include<cstdio>
using namespace std;
int a[200001],b,c,d,e,i,j,k,l,m,n,t,x,y;
char ch[2];
int main(){
    scanf("%d",&n);
    for(i=0;i<n;i++){
        scanf("%s",ch);
        if(ch[0]=='0'){
            scanf("%d",&x);
            a[x]++;
            printf("%d\n",a[x]);
        }
        else if(ch[0]=='1'){
            scanf("%d",&x);
            printf("%d\n",a[x]>0?1:0);
        }
        else if(ch[0]=='2'){
            scanf("%d",&x);
            a[x]=0;
        }
        else{
            scanf("%d%d",&b,&c);
            for(d=b;d<=c;d++)if(a[d]>0)printf("%d\n",d);
        }
    }
}
