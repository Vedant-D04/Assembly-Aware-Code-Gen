#include<cstdio>
int n;
int main(){
	scanf("%d",&n);
	int x=n/1000,y=n/100%10,z=n/10%10,w=n%10;
	if(x==y&&y==z||x==y&&y==w||x==z&&z==w||y==z&&z==w)printf("Yes");
	else printf("No");
	return 0;
}
