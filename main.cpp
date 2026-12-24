#include <iostream>
#include <conio.h>

using namespace std;


#define MAX_Y_SIZE		10
#define MAX_X_SIZE		10


int main(int argc, char* argv[])
{

	int Map[MAX_Y_SIZE][MAX_X_SIZE] =
	{
		{1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
		{1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
		{1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
		{1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
		{1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
		{1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
		{1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
		{1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
		{1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
		{1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
	};

	char MapData[10] = { ' ', '#', };

	bool bRunning = true;

	int PlayerX = 1;
	int PlayerY = 1;

	while (bRunning)
	{
		//Input
		int Key;
		Key = _getch();

		//Tick
		Key = tolower(Key);
		if (Key == 'w')
		{
			PlayerY--;
		}
		if (Key == 's')
		{
			PlayerY++;
		}
		if (Key == 'a')
		{
			PlayerX--;
		}
		if (Key == 'd')
		{
			PlayerX++;
		}
		if (Key == 27) //esc
		{
			bRunning = false;
		}



		//Render
		system("cls");
		for (int Y = 0; Y < MAX_Y_SIZE; ++Y)
		{
			for (int X = 0; X < MAX_X_SIZE; ++X)
			{
				if (PlayerX == X && PlayerY == Y)
				{
					cout << "P" << " ";
				}
				else
				{
					cout << MapData[Map[Y][X]] << " ";
				}
			}
			cout << endl;
		}
	}


	return 0;
}
