#include <cstdio>
using namespace std;
int n,m,a,b,c,d,tot=0,k,x[35],y[35];
int main(){
scanf("%d%d",&n,&m);
for(int i=0;i<n;i++){
scanf("%d",&k);
for(int j=0;j<k;j++){
scanf("%d",&x[j]);
}
for(int j=0;j<k-1;j++){
for(int z=j+1;z<k;z++){
if(x[j]>x[z]){
t=x[z];x[z]=x[j];x[j]=t;
}
}
}
for(int j=0;j<k;j++){
b=0;
for(int z=0;z<c;z++){
if(x[j]==y[z])b=1;
}
if(b==0){
y[c]=x[j];c++;
}
}
}
k=c;
c=0;
for(int j=0;j<k;j++){
b=0;
for(int z=0;z<n;z++){
a=0;
for(int t=0;t<x[z];t++){
if(y[j]==x[t])a=1;
}
if(a==0)b=1;
}
if(b==0)c++;
}
printf("%d\n",c);
}
