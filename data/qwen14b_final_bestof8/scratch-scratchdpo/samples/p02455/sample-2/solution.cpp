#include<cstdio>
#include<set>
using namespace std;
int n,x,tot;
char opt[5];
multiset<int>s;
int main(){
	scanf("%d",&n);
	while(n--){
		scanf("%s%d",opt,&x);
		if(opt[0]=='0'){
			s.insert(x);
			printf("%d\n",s.size());
		}
		else{
			printf("%d\n",s.count(x));
		}
	}
	return 0;
}
