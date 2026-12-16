#include <cstdio>
using namespace std;

int S[101],B[101][101],N,K;
bool flag;

void DFS(int step,int cnt[])
{
	if (step == N)
	{
		flag = true;
		return ;
	}
	for (int i = 0; i <= S[step]; i ++)
	{
		bool f = true;
		int temp[101];
		for (int j = 0; j < K; j ++)
		{
			cnt[j] -= B[step][j]*i;
			temp[j] = cnt[j];
			if (cnt[j] < 0)
			{
				f = false;
				break;
			}
		}
		if (f) DFS(step+1,temp);
		for (int j = 0; j < K; j ++) cnt[j] += B[step][j]*i;
		if (flag) return;
	}
}

int main()
{
	while (scanf("%d%d",&N,&K) != EOF && (N || K))
	{
		flag = false;
		for (int i = 0; i < K; i ++) scanf("%d",&S[i]);
		for (int i = 0; i < N; i ++)
			for (int j = 0; j < K; j ++)
				scanf("%d",&B[i][j]);
		int cnt[101] = {0};
		DFS(0,cnt);
		if (flag) printf("Yes\n");
		else printf("No\n");
	}
	return 0;
}
