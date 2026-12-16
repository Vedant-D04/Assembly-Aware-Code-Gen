#include<cstdio>
char a[100005],*b=a;
int main(){
	int n=scanf("%s",a);
	for(int x=n=0,*p=a;*p;++p,n+=*p=='g'){
		if(*p=='p'&&n){
			n-=printf("g");
			x+=printf("p");
		}
		else printf("%c",*p);
	}
	return printf("%d\n",x);
}
