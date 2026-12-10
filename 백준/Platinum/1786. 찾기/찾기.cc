#include <bits/stdc++.h>
#include <unordered_set>
#include <unordered_map>
using ll = long long;

std::string T, P;

// 14:14 시작
int main()
{
	std::ios::sync_with_stdio(false); std::cin.tie(0); std::cout.tie(0);

	std::getline(std::cin, T);
	std::getline(std::cin, P);

	std::vector<int> pi(P.size(), 0);

	
	for (int j = 0, i = 1; i < P.size(); ++i)
	{
		while (0 < j && P[i] != P[j])
		{
			j = pi[j - 1];
		}

		if (P[i] == P[j])
		{
			++j;
			pi[i] = j;
		}
	}

	int count = 0;
	std::vector<int> indexes;

	
	for (int j = 0, i = 0; i < T.size(); ++i)
	{
		while (0 < j && T[i] != P[j])
		{
			j = pi[j - 1];
		}
			
		if (T[i] == P[j])
		{
			if (j == P.size() - 1)
			{
				++count;
				indexes.push_back(i - P.size() + 1);
				j = pi[j];
			}
			else
			{
				++j;
			}
		}
	}

	std::cout << count << '\n';
	for(auto& itr : indexes)
	{
		std::cout << itr + 1 << ' ';
	}

	return 0;

}