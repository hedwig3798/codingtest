#include <bits/stdc++.h>
#include <unordered_set>
#include <unordered_map>
using ll = long long;

#define MAX_N 1000
#define MOD 1'000'000'003
int N, K;

int dp[MAX_N + 1][MAX_N + 1];

// 14:19 시작
// 15:30 1차 제출 (런타임 에러)
// 15:56 2차 제출 (틀렸습니다)
int main()
{
	std::ios::sync_with_stdio(false); std::cin.tie(0); std::cout.tie(0);

	std::cin >> N >> K;

	if (K == 1)
	{
		std::cout << N;
		return 0;
	}
	else if (N < (2 * K))
	{
		std::cout << 0;
		return 0;
	}

	for (int i = 0; i <= N; ++i)
	{
		dp[i][0] = 1;
	}
	dp[1][1] = 1;

	for (int i = 2; i <= N; ++i)
	{
		for (int j = 1; j <= K; ++j)
		{
			dp[i][j] = (dp[i - 1][j] + dp[i - 2][j - 1]) % MOD;
		}
	}

	std::cout << ((dp[N - 1][K] + dp[N - 3][K - 1]) % MOD);

	return 0;

}