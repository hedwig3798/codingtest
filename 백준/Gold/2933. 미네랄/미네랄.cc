#include <bits/stdc++.h>
#include <unordered_set>
#include <unordered_map>
using ll = long long;

#define MAX_R 100

int R, C, N;

char cave[MAX_R][MAX_R] = { 0, };

int dx[] = { 0, 1, -1, 0 };
int dy[] = { 1, 0, 0, -1 };

void ProcessClauster()
{
	bool isVisit[MAX_R][MAX_R] = { 0, };

	for (int i = 0; i < R; ++i)
	{
		for (int j = 0; j < C; ++j)
		{
			if (true == isVisit[i][j]
				|| '.' == cave[i][j])
			{
				continue;
			}

			std::queue<std::pair<int, int>> q;
			q.push({ i, j });
			isVisit[i][j] = true;
			bool isFalling = true;

			std::vector<std::pair<int, int>> claster;
			claster.push_back({ i, j });

			while (false == q.empty())
			{
				auto curr = q.front();
				q.pop();

				int cx = curr.first;
				int cy = curr.second;

				for (int k = 0; k < 4; ++k)
				{
					int nx = cx + dx[k];
					int ny = cy + dy[k];

					if (nx >= R)
					{
						isFalling = false;
					}
					if (nx < 0 || nx >= R || ny < 0 || ny >= C)
					{
						continue;
					}

					if (true == isVisit[nx][ny]
						|| '.' == cave[nx][ny])
					{
						continue;
					}


					q.push({ nx, ny });
					isVisit[nx][ny] = true;
					claster.push_back({ nx,ny });
				}
			}

			if (true == isFalling)
			{
				for (auto& itr : claster)
				{
					cave[itr.first][itr.second] = '.';
				}

				int fallCount = MAX_R + 1;
				for(auto& itr : claster)
				{
					int x = itr.first;
					int y = itr.second;

					for (int k = 1; k <= R; ++k)
					{
						if (x + k == R || 'x' == cave[x + k][y] )
						{
							fallCount = std::min(k - 1, fallCount);
							break;
						}
					}
				}

				for (auto& itr : claster)
				{
					cave[itr.first + fallCount][itr.second] = 'x';
				}

				return;
			}
		}
	}
}

int main()
{
	std::ios::sync_with_stdio(false); std::cin.tie(0); std::cout.tie(0);

	std::cin >> R >> C;

	for (int i = 0; i < R; ++i)
	{
		for (int j = 0; j < C; ++j)
		{
			std::cin >> cave[i][j];
		}
	}

	std::cin >> N;
	bool isRight = true;
	for (int i = 0; i < N; ++i)
	{
		int h;
		std::cin >> h;
		h = R - h;

		if (isRight)
		{
			for (int j = 0; j < C; ++j)
			{
				if ('x' == cave[h][j])
				{
					cave[h][j] = '.';
					ProcessClauster();
					break;
				}
			}
		}
		else
		{
			for (int j = C - 1; j >= 0; --j)
			{
				if ('x' == cave[h][j])
				{
					cave[h][j] = '.';
					ProcessClauster();
					break;
				}
			}
		}
		isRight = !isRight;
	}

	for (int i = 0; i < R; ++i)
	{
		for (int j = 0; j < C; ++j)
		{
			std::cout << cave[i][j];
		}
		std::cout << '\n';
	}
	

	return 0;

}