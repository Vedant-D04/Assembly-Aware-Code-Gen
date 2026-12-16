#include<cstdio>
int main(){
	char t[1005],p[1005];
	scanf("%s%s",t,p);
	int tl=strlen(t),pl=strlen(p);
	for(int i=0;i<=tl-pl;i++){
		int j;
		for(j=0;j<pl;j++)
			if(t[i+j]!=p[j]) break;
		if(j==pl) printf("%d\n",i);
	}
	return 0;
}
