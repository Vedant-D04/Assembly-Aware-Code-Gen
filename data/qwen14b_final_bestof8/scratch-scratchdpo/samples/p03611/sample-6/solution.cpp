#include<cstdio>
#include<algorithm>
int a[100000];
int main(){
	int n;
	scanf("%d",&n);
	for(int i=0;i<n;++i)scanf("%d",a+i);
	std::sort(a,a+n);
	int cnt=0;
	for(int i=0;i<n;++i){
		int x=a[i];
		int y=a[n-1-i];
		if(x==y)cnt++;
		else if(x+1==y)cnt++;
		else if(x-1==y)cnt++;
	}
	cnt/=2;
	printf("%d\n",cnt);
	return 0;
}
