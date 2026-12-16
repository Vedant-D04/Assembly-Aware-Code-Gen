#include<cstdio>
int main(){
	int t;
	while((t=getchar())!=EOF){
		if(t=='#')return 0;
		ungetc(t,stdin);
		int cnt=0;
		char c;
		scanf("%c",&c);
		while(c!='\n'){
			int tmp=c-'0';
			if(tmp<=3)tmp++;
			else if(tmp>=7)tmp--;
			else tmp+=2;
			scanf("%c",&c);
			if(c!='\n'){
				int nxt=c-'0';
				if(nxt<=3)nxt++;
				else if(nxt>=7)nxt--;
				else nxt+=2;
				cnt+=tmp==nxt;
			}
		}
		printf("%d\n",cnt);
	}
}
