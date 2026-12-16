#include<cstdio>
#include<cstring>
int f[37],a[15];
char s[14];
void add(int t)
{
	int i;
	for(i=0;i<=f[0]&&t;++i)
		if((a[i]+=t)>=f[t])
			t=a[i]/f[t],a[i]-=t*f[t];
		else
			t=0;
	while(t)
		if((a[f[0]++]=t)>=f[t])
			t=a[f[0]-1]/f[t],a[f[0]-1]-=t*f[t];
		else
			t=0;
}
int main()
{
	int n,m,i,j,k,l,t;
	while(scanf("%d %s",&n,s),n||*s!=48)
	{
		f[0]=0;
		for(i=1;i<=n;++i)
			f[i]=f[i-1]*i;
		for(i=0;s[i];++i)
			if(s[i]>='A')
				s[i]-=7;
			else
				s[i]-=48;
		l=strlen(s);
		for(i=0;i<l;++i)
			add(s[l-i-1]);
		k=a[0];
		for(i=1;i<=k;++i)
			if(a[i]>=f[n])
				a[i]-=f[n],++a[i+1];
		for(i=k+1;;++i)
			if(a[i])
				--k;
			else
				break;
		j=0;
		for(i=1;i<=k;++i)
			if(a[i]%f[n])
				break;
			else
				++j;
		printf("%d\n",j);
	}
	return 0;
}
