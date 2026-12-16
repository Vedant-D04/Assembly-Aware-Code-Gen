#include<cstdio>
using namespace std;
int n,i,j,k,p,t,flag,flag1,a[36][2],b[36][2];
char c;
int main(){
scanf("%d",&n);
for(i=0;i<n;i++){
    scanf(" %c%d",&c,&t);
    a[i][0]=t;b[i][0]=t;
    if(c=='S')a[i][1]=1,b[i][1]=1;
    else if(c=='H')a[i][1]=2,b[i][1]=2;
    else if(c=='C')a[i][1]=3,b[i][1]=3;
    else if(c=='D')a[i][1]=4,b[i][1]=4;
}
for(i=0;i<n-1;i++)
    for(j=i+1;j<n;j++)
        if(a[i][0]==a[j][0])flag=1;
for(i=0;i<n-1;i++){
    for(j=n-1;j>i;j--){
        if(a[j][0]<a[j-1][0]){
            t=a[j][0];a[j][0]=a[j-1][0];a[j-1][0]=t;
            t=a[j][1];a[j][1]=a[j-1][1];a[j-1][1]=t;
        }
    }
}
for(i=0;i<n-1;i++)
    for(j=i+1;j<n;j++)
        if(a[i][0]==a[j][0])flag1=1;
printf("%c%d",a[0][1]+64,a[0][0]);
for(i=1;i<n;i++)printf(" %c%d",a[i][1]+64,a[i][0]);
if(flag==flag1)printf("\nStable");
else printf("\nNot stable");
for(i=0;i<n-1;i++){
    p=i;
    for(j=i+1;j<n;j++){
        if(b[j][0]<b[p][0])p=j;
    }
    t=b[i][0];b[i][0]=b[p][0];b[p][0]=t;
    t=b[i][1];b[i][1]=b[p][1];b[p][1]=t;
}
printf("\n%c%d",b[0][1]+64,b[0][0]);
for(i=1;i<n;i++)printf(" %c%d",b[i][1]+64,b[i][0]);
if(flag==flag1)printf("\nStable");
else printf("\nNot stable");
return 0;
}
