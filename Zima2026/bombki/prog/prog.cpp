#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main()
{
	// input
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
	vector<long long> boxes;
	vector<long long> balls;
	long long N = 0;
	long long O = 0;
	long long R = 0;
	cin >> N >> R;
	for (long long i = 0; i < N; i++)
	{
		long long tmp = 0;
		cin >> tmp;
		boxes.emplace_back(tmp);
	}
	cin >> O;
	for (long long i = 0; i < O; i++)
	{
		long long tmp = 0;
		cin >> tmp;
		balls.emplace_back(tmp);
	}
	// compute
	sort(boxes.begin(), boxes.end(), greater<long long>());
	sort(balls.begin(), balls.end(), greater<long long>());
	long long turns = 0;
	long long sum_boxes = 0;
	long long sum_balls = 0;
	for (long long i = 0; i < N; i++) // sum boxes
	{
		sum_boxes = sum_boxes + boxes[i];
	}
	for (long long i = 0; i < O; i++) // sum balls
	{
		sum_balls = sum_balls + balls[i];
	}
	if (sum_boxes > sum_balls) // if boxes need more balls than there are present
	{
		cout << "NIE\n" << (sum_boxes - sum_balls) << "\n"; // output how many are needed
	}
	else
	{
		long long tmp = 0; // "carry"
		for (long long i = 0; i < N; i++) // for every box
		{
			while (tmp < boxes[i])
			{
				tmp = tmp + balls[0]; // always adds largest
				turns = turns + 1;
				swap(balls[0], balls.back());
				balls.pop_back();
			}
		}
		// output
		if (turns > R)
		{
			cout << "NIE\n" << turns << "\n"; // more turns required
		}
		else
		{
			cout << "TAK\n" << (sum_balls - sum_boxes) << "\n";
		}
	}
	return 0;
}
