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
	boxes.reserve(N); // without reserve the vector doubles capacity and may exceed the memory limit
	for (long long i = 0; i < N; i++)
	{
		long long tmp = 0;
		cin >> tmp;
		boxes.emplace_back(tmp);
	}
	cin >> O;
	balls.reserve(O);
	for (long long i = 0; i < O; i++)
	{
		long long tmp = 0;
		cin >> tmp;
		balls.emplace_back(tmp);
	}
	// compute
	sort(boxes.begin(), boxes.end(), greater<long long>()); // descending - largest box first
	sort(balls.begin(), balls.end());                       // ascending - largest ball at the end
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
				tmp = tmp + balls.back(); // always the largest remaining ball
				turns = turns + 1;
				balls.pop_back();
			}
			tmp = tmp - boxes[i]; // overflow continues to the next box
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
