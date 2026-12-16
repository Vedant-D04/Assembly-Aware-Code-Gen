#include <stdio.h>
int n,m,a,b;
int main(){
scanf("%d%d%d",&n,&a,&b);
m=n-1;
if (m&1) printf("Alice");
else printf("Bob");
return 0;
}
