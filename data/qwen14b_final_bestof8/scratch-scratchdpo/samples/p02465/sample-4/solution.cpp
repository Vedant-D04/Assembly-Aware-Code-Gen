#include<stdio.h>
int a[200005],b[200005];
int main(){
	int n,m;
	scanf("%d",&n);
	for(int i=0;i<n;i++)scanf("%d",a+i);
	scanf("%d",&m);
	for(int i=0;i<m;i++)scanf("%d",b+i);
	int j=0;
	for(int i=0;i<n;i++){
		if(a[i]==b[j])j++;
		else printf("%d\n",a[i]);
	}
	return 0;
}
