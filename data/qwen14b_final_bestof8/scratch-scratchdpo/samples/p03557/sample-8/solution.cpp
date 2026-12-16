#include<cstdio>
using namespace std;
int n,a[100001],b[100001],c[100001],ans=0;
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++)scanf("%d%d%d",&a[i],&b[i],&c[i]);
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++)
			if(b[j]>a[i])
				for(int k=1;k<=n;k++)
					if(c[k]>b[j])ans++;
	printf("%d",ans);
	return 0;
}
