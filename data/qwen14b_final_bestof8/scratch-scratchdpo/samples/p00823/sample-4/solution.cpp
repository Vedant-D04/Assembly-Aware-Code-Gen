#include<cstdio>
#include<cstring>
char s[100];
int w[1000],vis[1000],t;
int main(){
	while(gets(s)){
		if(strcmp(s,"END_OF_FIRST_PART")==0)break;
		int i=0,j=strlen(s)-1;
		while(i<j&&s[i]==' ')i++;
		while(j>=i&&s[j]==' ')j--;
		int v=0;
		for(int k=j;k>=i;k--){
			if(s[k]>='0'&&s[k]<='9')v=v*10+s[k]-'0';
			else break;
		}
		j=min(j,i+1);
		w[s[i]-'A'+(s[j]-'A'<<5)]=v;
		vis[s[i]-'A'+(s[j]-'A'<<5)]=1;
	}
	while(gets(s)){
		if(!s[0])break;
		int i=0,l=strlen(s),ans=0,flag=1;
		while(i<l){
			if(s[i]=='('){
				int j=i,cnt=1;
				while(cnt){
					j++;
					if(s[j]=='(')cnt++;
					else if(s[j]==')')cnt--;
				}
				char ss[100];
				memcpy(ss,s+i+1,j-i-2);
				ss[j-i-2]=0;
				int t=0;
				while(j<l&&s[j]>='0'&&s[j]<='9'){
					t=t*10+s[j]-'0';
					j++;
				}
				if(!t)t=1;
				int tmp=0;
				if(flag){
					flag=0;
					printf("%d",tmp);
				}
				else printf("UNKNOWN");
				i=j;
			}
			else{
				int j=i+1;
				int id=s[i]-'A'+(s[j]-'A'<<5);
				while(j<l&&s[j]>='a'&&s[j]<='z')j++;
				int t=0;
				while(j<l&&s[j]>='0'&&s[j]<='9'){
					t=t*10+s[j]-'0';
					j++;
				}
				if(!t)t=1;
				if(vis[id]){
					int tmp=w[id]*t;
					if(flag){
						flag=0;
						printf("%d",tmp);
					}
					else printf("UNKNOWN");
				}
				else flag=0;
				i=j;
			}
		}
		if(flag)printf("\n");
		else printf("UNKNOWN\n");
	}
	return 0;
}
