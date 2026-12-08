#include <bits/stdc++.h>
#include <unordered_set>
#include <unordered_map>
using ll = long long;

#define MAX_N 50
int N;

struct Empolyee
{
	int upper;
	int needTime;
	std::vector<int> junior;
};

Empolyee empolyes[MAX_N] = {};

int GetTime(int _e)
{
	if (0 == empolyes[_e].junior.size())
	{
		empolyes[_e].needTime = 0;
		return empolyes[_e].needTime + 1;
	}

	std::vector<int> needTimer;
	for(auto& j : empolyes[_e].junior)
	{
		needTimer.push_back(GetTime(j));
	}

	std::sort(needTimer.begin(), needTimer.end(), std::greater<int>());

	int maxT = needTimer[0];
	for (int i = 1; i < needTimer.size(); ++i)
	{
		maxT = std::max(maxT, needTimer[i] + i);
	}

	empolyes[_e].needTime = maxT;
	return maxT + 1;
}

// 14:13 시작
int main()
{
	std::ios::sync_with_stdio(false); std::cin.tie(0); std::cout.tie(0);
	
	std::cin >> N;

	std::cin >> empolyes[0].upper;

	for (int i = 1; i < N; ++i)
	{
		std::cin >> empolyes[i].upper;
		empolyes[empolyes[i].upper].junior.push_back(i);
	}

	std::cout << GetTime(0) - 1;

	return 0;

}