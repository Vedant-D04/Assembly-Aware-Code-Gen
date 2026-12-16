#include<cstdio>
int n,i,x;
int main(){
scanf("%d",&n);
if(n==1) {puts("0"); return 0;}
for(i=2;i*i<=n;i++){
x=0;while(n%i==0){n/=i;x++;}
if(x) x--;
}
if(n>1) x++;
printf("%d\n",x);
return 0;
}
