#include<cstdio>
#include<vector>
using namespace std;
struct node{
	int f,s;
	node(int x,int y){f=x;s=y;}
};
vector<int> v;
vector<node> ans;
int n,a[55],x,y,m;
bool f;
void dfs(int t){
	if(t==n){
		f=true;
		return;
	}
	for(int i=0;i<n;i++)
		if(a[i]==0){
			x=0;
			for(int j=0;j<ans.size();j++)
				x+=ans[j].s;
			y=0;
			for(int j=i+1;j<n;j++)
				if(a[j]>0)
					y++;
			if(x%a[i]==0||t+y==n-1){
				a[i]=-1;
				ans.push_back(node(0,a[i]));
				dfs(t+1);
				if(f)
					return;
				ans.pop_back();
				a[i]=0;
			}
		}
}
int main(){
	while(scanf("%d",&n)!=EOF){
		if(n==0)
			break;
		for(int i=0;i<n;i++)
			scanf("%d",&a[i]);
		f=false;
		dfs(0);
		if(!f){
			printf("No\n");
			continue;
		}
		for(int i=0;i<ans.size();i++)
			v.push_back(-ans[i].s);
		for(int i=0;i<v.size()-1;i++)
			printf("%d ",v[i]);
		printf("%d\n",v[v.size()-1]);
		v.clear();
		ans.clear();
	}
	return 0;
}
