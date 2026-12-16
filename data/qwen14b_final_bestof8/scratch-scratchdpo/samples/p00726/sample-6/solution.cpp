#include <cstdio>
char s[105],c;
int t,n,i,l;
long long len;
void dfs(int x){
	if(s[x]=='('){
		l=0;
		while(s[++x]!='('&&s[x]!=')')
			l=l*10+s[x]-'0';
		dfs(++x);
		while(--l)
			dfs(x);
		if(s[x]==')')
			return;
	}else if(s[x]==')'){
		return;
	}else{
		if(i<len+1){
			c=s[x];
			i--;
		}
		len++;
	}
}
int main(){
	while(scanf("%s%d",s,&i)!=EOF){
		if(!s[0]&&!i)
			break;
		len=0;
		dfs(0);
		if(!len||i>=len)
			printf("0\n");
		else
			printf("%c\n",c);
	}
	return 0;
}
