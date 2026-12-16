#include<cstdio>
int main(){
	int i,p=0,j,t=0,n,m;
	char c,x;
	while(scanf("%c",&c)!=EOF){
		if(c=='(')n=0;
		else if(c==')'){scanf("%c",&c);p=t;}
		else if(c>='0'&&c<='9'){
			n=n*10+c-'0';
			scanf("%c",&c);
			if(c==')'){scanf("%c",&c);p=t;}
		}
		else{
			if(p>=i+1){printf("%c",c);return 0;}
			t++;
			if(t==p+1){printf("%c",c);}
			for(j=1;j<n;j++){
				if(p+j>=i+1){printf("%c",c);return 0;}
				t++;
				if(t==p+j+1){printf("%c",c);}
			}
		}
		if(c==' ')break;
	}
	scanf("%d",&i);
	if(i==0)printf("0");
	return 0;
}
