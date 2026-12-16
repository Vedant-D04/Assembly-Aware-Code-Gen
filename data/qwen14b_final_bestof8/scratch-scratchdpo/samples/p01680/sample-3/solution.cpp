#include <cstdio>
using namespace std;

int main()
{
	int N, M;
	while(scanf("%d%d", &N, &M)!=EOF && N!=0)
	{
		bool link[100001][100001];
		int a, b;
		for(int i=0; i<M; i++)
		{
			scanf("%d%d", &a, &b);
			link[a][b] = true;
			link[b][a] = true;
		}
		int ans = 0;
		for(int i=1; i<=N; i++)
		{
			bool mark[100001];
			int top = 0;
			mark[i] = true;
			for(int j=1; j<=N; j++)
			{
				if(link[i][j])
				{
					top++;
					for(int k=1; k<=N; k++)
						mark[k] |= link[j][k];
				}
			}
			for(int j=1; j<=N; j++)
				if(mark[j])
					top--;
			ans = (ans + top + 1) % 1000000007;
		}
		printf("%d\n", ans);
	}
	return 0;
}
