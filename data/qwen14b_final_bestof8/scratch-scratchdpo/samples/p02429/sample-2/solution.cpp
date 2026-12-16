#include<cstdio>
#include<algorithm>
using namespace std;
int n,m,a[19],b[1<<18];
void print(int x)
{
	int i,t=0;
	for(i=0;i<m;i++) if(x&(1<<i)) b[t++]=a[i];
	b[t]=-1;
	printf("%d:",x);
	for(i=0;b[i]!=-1;i++) printf(" %d",b[i]);
	printf("\n");
}
int main()
{
	int i,j,k;
	scanf("%d%d",&n,&m);
	for(i=0;i<m;i++) scanf("%d",&a[i]);
	sort(a,a+m);
	print(0);
	for(i=1;i<(1<<m);i++)
	{
		k=a[31-__builtin_clz(i&-i)];
		j=i;
		while(j)
		{
			if((j&1)&&(k<a[j&-j])) break;
			j=(j-1)&i;
		}
		if(!j) print(i);
	}
	return 0;
}
