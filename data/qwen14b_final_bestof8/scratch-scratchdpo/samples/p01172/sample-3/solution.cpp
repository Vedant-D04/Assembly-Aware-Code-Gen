#include<cstdio>
#include<map>
using namespace std;
int main(){
	int a,b;
	while(scanf("%d%d",&a,&b)!=EOF){
		if(a==0&&b==0)break;
		map<int,int> m;
		int cnt=0;
		bool flag=false;
		int start=-1;
		while(a!=0){
			if(m.find(a)!=m.end()){
				start=m[a];
				flag=true;
				break;
			}
			m[a]=cnt;
			a*=10;
			cnt++;
		}
		if(flag)printf("%d %d\n",start,cnt-start);
		else printf("%d %d\n",cnt,0);
	}
	return 0;
}
