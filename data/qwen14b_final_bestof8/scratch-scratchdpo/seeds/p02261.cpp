#include <iostream>
#include <algorithm>
#include <stdio.h>
using namespace std;

void bubbleSort(struct Card A[], int N);//バブルソート関数
void selectionSort(struct Card A[], int N);//選択ソート関数
void trace(struct Card A[], int N);//配列の要素を順番に出力
bool isStable(struct Card i[], struct Card j[],int N);//ソート結果安定・不安定判断関数
bool DataEqual(struct Card* in, struct Card* out);

struct Card
{
	char suit, value;
};

int main()
{
	int N;
	Card card0[36];
	Card card1[36];
	Card card2[36];

	cin >> N;

	for (int i = 0;i<N;i++)
	{
		cin >> card1[i].suit >> card1[i].value;
		card2[i] = card1[i];
		card0[i] = card1[i];
	}

	bubbleSort(card1, N);
	trace(card1, N);
	if(isStable(card0,card1,N))
	{
		cout << "Stable" << '\n';
	}
	else
	{
		cout << "Not stable" << '\n';
	}

	selectionSort(card2, N);
	trace(card2, N);
	if (isStable(card0, card2, N))
	{
		cout << "Stable" << '\n';
	}
	else
	{
		cout << "Not stable" << '\n';
	}


	return 0;
}

void bubbleSort(Card A[], int N)
{
	bool flag = 1;
	int  c;
	Card v;
	c = 0;

	while (flag)
	{
		flag = 0;
		for (int j = N - 1;j > 0;j--)//数列最後尾から順に逆順要素の有無確認
		{
			if (A[j].value < A[j - 1].value)//逆順要素入れ替え
			{
				v = A[j];
				A[j] = A[j - 1];
				A[j - 1] = v;
				c = c + 1;
				flag = 1;//逆順要素入れ替えした場合、flag=1にする。
			}
		}
	}
}
void selectionSort(struct Card A[], int N)
{
	int minj;
	Card v;
	int c = 0;

	for (int i = 0;i < N;i++)
	{
		minj = i;

		for (int j = i; j<N;j++)//未整列の領域（iからn-1）から最小値検索
		{
			if (A[j].value < A[minj].value)
			{
				minj = j;
			}
		}
		v = A[i];
		A[i] = A[minj];
		A[minj] = v;
		if (i != minj)c = c + 1;
	}
}

void trace(struct Card A[], int N)
{
	cout << A[0].suit << A[0].value;
	for (int i = 1;i < N;i++)
	{
		cout << " " <<A[i].suit << A[i].value;
	}
	cout << endl;
}

bool isStable(struct Card in[], struct Card out[], int N)
{
	for (int i = 0; i < N; i++)
	{
		for (int j = i + 1; j < N; j++)
		{
			for (int a = 0; a < N; a++)
			{
				for (int b = a + 1; b < N; b++)
				{
					if (in[i].value == in[j].value && DataEqual(&in[i],&out[b]) && DataEqual(&in[j], &out[a]))
					{
						return false;
					}
				}
			}
		}
	}
	return true;
}

bool DataEqual(struct Card* in, struct Card* out)
{
	return in->value == out->value && in->suit == out->suit;
}
