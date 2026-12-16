#include <cstdio>
#include <cstring>
using namespace std;
int n, a[110][7], x[7];
bool f, ff;
int main()
{
	scanf("%d", &n);
	for (int i = 1; i <= n; i++)
	{
		f = false;
		scanf("%d%d%d%d%d%d", &a[i][1], &a[i][2], &a[i][3], &a[i][4], &a[i][5], &a[i][6]);
		for (int j = 1; j <= 6 && !f; j++)
			for (int k = 1; k <= 6 && !f; k++)
				if (k != j)
				{
					ff = true;
					for (int l = 1; l <= 6; l++)
						if (l != j && l != k)
							x[l] = a[i][l];
					x[j] = a[i][k];
					x[k] = a[i][j];
					for (int l = 1; l <= n && ff; l++)
						if (i != l)
						{
							for (int m = 1; m <= 6 && ff; m++)
								for (int o = 1; o <= 6 && ff; o++)
									if (o != m)
									{
										int y[7];
										for (int p = 1; p <= 6; p++)
											if (p != m && p != o)
												y[p] = a[l][p];
										y[m] = a[l][o];
										y[o] = a[l][m];
										bool gg = true;
										for (int p = 1; p <= 6; p++)
											gg &= x[p] == y[p];
										if (gg)
											ff = false;
									}
						}
					if (ff)
						f = true;
				}
		if (!f)
		{
			printf("No");
			return 0;
		}
	}
	printf("Yes");
	return 0;
}
