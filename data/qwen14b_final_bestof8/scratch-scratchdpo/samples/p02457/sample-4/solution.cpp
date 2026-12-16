#include<cstdio>
int s[1000005],a,c,d;
int main(){
	while(scanf("%d",&c)!=EOF){
		if(c==0){scanf("%d",&d);s[d]++;printf("%d\n",++a);}
		else if(c==1){scanf("%d",&d);printf("%d\n",s[d]);}
		else if(c==2){scanf("%d",&d);s[d]--;a--;}
		else{
			scanf("%d%d",&a,&b);
			for(c=a;c<=b;c++)
				if(s[c])printf("%d\n",c);
		}
	}
	return 0;
}
