#include<cstdio>
int main()
{
	char t[1005],p[1005];
	int i,j;
	scanf("%s%s",t,p);
	for(i=0;t[i];i++)
		if(t[i]==p[0])
			for(j=1;p[j]&&t[i+j]==p[j];j++);
			if(!p[j])printf("%d\n",i);
	return 0;
}
