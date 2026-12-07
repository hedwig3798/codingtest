#include <bits/stdc++.h>
#include <unordered_set>
#include <unordered_map>
using ll = long long;

#define MAX_R 1501

int R, C;
char lake[MAX_R][MAX_R] = { 0, };
int meltTime[MAX_R][MAX_R] = { 0, };
bool isVisit[MAX_R][MAX_R] = { 0, };

int dx[] = { 0, 1, 0, -1 };
int dy[] = { 1, 0, -1, 0 };

// 15:34 시작
int main()
{
	std::ios::sync_with_stdio(false); std::cin.tie(0); std::cout.tie(0);

	std::cin >> R >> C;

	std::pair<int, int> swan[2];
	int ind = 0;
	std::priority_queue<std::vector<int>> pq;

	for (int i = 0; i < R; ++i)
	{
		for (int j = 0; j < C; ++j)
		{
			std::cin >> lake[i][j];
			if ('L' == lake[i][j])
			{
				pq.push({ 0, i, j });
				meltTime[i][j] = 0;
				swan[ind++] = { i, j };
			}
			else if ('.' == lake[i][j])
			{
				pq.push({ 0, i, j });
				meltTime[i][j] = 0;
			}
			else
			{
				meltTime[i][j] = -1;
			}
		}
	}

	while (false == pq.empty())
	{
		auto curr = pq.top();
		pq.pop();

		int ct = -curr[0];
		int cx = curr[1];
		int cy = curr[2];

		for (int i = 0; i < 4; ++i)
		{
			int nx = cx + dx[i];
			int ny = cy + dy[i];

			if (nx < 0 || nx >= R || ny < 0 || ny >= C)
			{
				continue;
			}

			if (-1 != meltTime[nx][ny])
			{
				continue;
			}

			meltTime[nx][ny] = ct + 1;
			pq.push({ -meltTime[nx][ny], nx, ny });
		}
	}


	std::priority_queue<std::vector<int>> pq_2;
	int maxDay = 0;
	pq_2.push({ 0, swan[0].first, swan[0].second });
	isVisit[swan[0].first][swan[0].second] = true;

	while (false == pq_2.empty())
	{
		auto curr = pq_2.top();
		pq_2.pop();

		int ct = -curr[0];
		int cx = curr[1];
		int cy = curr[2];

		maxDay = std::max(maxDay, ct);

		for (int i = 0; i < 4; ++i)
		{
			int nx = cx + dx[i];
			int ny = cy + dy[i];

			if (nx < 0 || nx >= R || ny < 0 || ny >= C || true == isVisit[nx][ny])
			{
				continue;
			}

			if (swan[1].first == nx && swan[1].second == ny)
			{
				std::cout << maxDay;
				return 0;
			}

			isVisit[nx][ny] = true;
			pq_2.push({ -meltTime[nx][ny], nx, ny });
		}
	}

	return 0;

}