#include<cstdio>
int a[200000],b[200000];
int main(){
	int n,m;
	scanf("%d",&n);
	for(int i=0;i<n;i++)scanf("%d",a+i);
	scanf("%d",&m);
	for(int i=0;i<m;i++)scanf("%d",b+i);
	int p=0,q=0;
	while(p<n&&q<m){
		if(a[p]<b[q])printf("%d\n",a[p]),p++;
		else if(a[p]>b[q])q++;
		else p++,q++;
	}
	while(p<n)printf("%d\n",a[p++]);
	return 0;
}
