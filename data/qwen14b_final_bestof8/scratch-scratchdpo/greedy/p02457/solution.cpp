#include<cstdio>
#include<set>
using namespace std;
int main(){
	int q;
	scanf("%d",&q);
	set<int> s;
	while(q--){
		int op,x,y;
		scanf("%d%d",&op,&x);
		if(op==0){
			s.insert(x);
			printf("%d\n",s.size());
		}
		else if(op==1){
			printf("%d\n",s.count(x));
		}
		else if(op==2){
			s.erase(x);
		}
		else{
			scanf("%d",&y);
			for(auto it=s.lower_bound(x);it!=s.upper_bound(y);it++){
				printf("%d\n",*it);
			}
		}
	}
	return 0;
}
