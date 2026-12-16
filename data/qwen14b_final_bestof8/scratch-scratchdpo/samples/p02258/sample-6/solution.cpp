#include<cstdio>
int a,b,c,d,n;
int main(){
	scanf("%d",&n);
	b=-1<<29;
	for(int i=0;i<n;++i){
		scanf("%d",&a);
		d=a-b;
		if(d>0)b=b<a?a:b;
		c=c<d?d:c;
	}
	printf("%d\n",c);
	return 0;
}
