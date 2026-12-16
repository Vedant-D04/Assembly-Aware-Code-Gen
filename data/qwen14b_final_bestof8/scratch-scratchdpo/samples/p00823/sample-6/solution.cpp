#include<cstdio>
#include<cstring>
char s[85];
int w[200],flag=0;
void cal(int i){
	int n=1,j=i;
	while(s[i]>='0'&&s[i]<='9')n=n*10+s[i++]-'0';
	for(;j<i;j++)
		w[s[j]]+=n;
}
int main(){
	while(scanf("%s",s)!=EOF&&strcmp(s,"END_OF_FIRST_PART")){
		w[s[0]]=atoi(s+1);
		if(strlen(s)>2)w[s[1]]=atoi(s+2);
	}
	while(scanf("%s",s),s[0]){
		memset(w,0,sizeof(w));
		flag=0;
		for(int i=0;i<strlen(s);i++){
			if(s[i]=='('){
				cal(i+1);
				i=strlen(s);
			}
			else if(s[i]==')'){
				int j=i-1,k=0;
				while(s[j]>='0'&&s[j]<='9'){
					k=k*10+s[j--]-'0';
				}
				for(j=i-1;j>=0;j--){
					if(s[j]=='('){
						for(int l=j+1;l<i;l++)w[s[l]]*=k;
						break;
					}
					else w[s[j]]*=k;
				}
			}
			else if(s[i+1]>='0'&&s[i+1]<='9'){
				cal(i+1);
				i++;
			}
			else w[s[i]]+=1;
		}
		int ans=0;
		for(int i=65;i<=122;i++)
			if(w[i])ans+=w[i]*w[i];
		if(ans)printf("%d\n",ans);
		else printf("UNKNOWN\n");
	}
	return 0;
}
