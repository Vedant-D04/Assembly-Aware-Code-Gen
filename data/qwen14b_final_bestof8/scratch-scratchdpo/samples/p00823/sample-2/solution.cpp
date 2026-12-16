#include<cstdio>
#include<cstring>
using namespace std;
char s[85],c[4];
int a[26][26],n,v,i,j,k,t,p,q;
int main()
{
	for(;scanf("%s",c),strcmp(c,"END_OF_FIRST_PART");)
	{
		scanf("%d",&v);
		if(strlen(c)==1)a[c[0]-'A'][0]=v;
		else a[c[0]-'A'][c[1]-'a']=v;
	}
	while(scanf("%s",s),s[0]!='0')
	{
		n=0; p=1;
		for(i=0;s[i];i+=k)
		{
			k=1; t=0;
			if(s[i]=='('){p*=t;continue;}
			if(s[i]==')'){p/=t;continue;}
			c[0]=s[i]; c[1]=0;
			if(islower(s[i+1])){c[1]=s[++i]; k++;}
			if(isdigit(s[i+k]))
			{
				j=i+k;
				while(isdigit(s[j]))t=t*10+s[j++]-'0';
				k=j-i;
			}
			else t=1;
			if(a[c[0]-'A'][c[1]-'a'])n+=a[c[0]-'A'][c[1]-'a']*t*p;
			else{n=-1;break;}
		}
		if(n==-1)printf("UNKNOWN\n");
		else printf("%d\n",n);
	}
	return 0;
}
