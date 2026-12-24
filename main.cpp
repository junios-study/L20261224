#include <iostream>

using namespace std;


//int, char, bool, float

int main(int argc, char* argv[])
{
	int Inventory[10] = { 0, };

	//숫자로 모양이던, 그림, 문자 맵핑(사상)
	int Map[3][3] =
	{
		{1, 2, 3},
		{4, 5, 6},
		{7, 8, 9}
	};

	for (int i = 0; i < 10; ++i)
	{
		Inventory[i] = 1;
	}

	//다중 반복문
	for (int Y = 0; Y < 3; ++Y)
	{
		for (int X = 0; X < 3; ++X)
		{
			cout << Map[Y][X] << ", ";
		}
		cout << endl;
	}
	cout << endl;


	return 0;
}