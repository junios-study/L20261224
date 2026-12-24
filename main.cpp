#include <iostream>
#include <conio.h>

using namespace std;

#define MAX_Y_SIZE		10
#define MAX_X_SIZE		10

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

//M
char MapData[10] = { ' ', '#', };

bool bRunning = true;



int PlayerX = 1;
int PlayerY = 1;
char PlayerShape = 'P';

int MonsterX = 8;
int MonsterY = 8;
char MonsterShape = 'M';
int MonterExcuteMoveTick = 15;
int MonsterTickCount = 1;

int NextPlayerX = PlayerX;
int NextPlayerY = PlayerY;
int NextMonsterX = MonsterX;
int NextMonsterY = MonsterY;

//Declare
void Input();
void Render();
void Tick();


//함수로 쪼갬 : 여러명이한다
//
int main(int argc, char* argv[])
{
	while (bRunning)
	{
		Input();
		Tick();
		Render();
	}

	return 0;
}

//Implementaion, Define
void Input()
{
	int Key = 0;

	if (_kbhit())
	{
		Key = _getch();
		//Tick
		Key = tolower(Key);
	}

	if (Key == 'w')
	{
		NextPlayerY--;
	}
	if (Key == 's')
	{
		NextPlayerY++;
	}
	if (Key == 'a')
	{
		NextPlayerX--;
	}
	if (Key == 'd')
	{
		NextPlayerX++;
	}
	if (Key == 27) //esc
	{
		bRunning = false;
	}
}

void Render()
{
	//Render
	system("cls");
	for (int Y = 0; Y < MAX_Y_SIZE; ++Y)
	{
		for (int X = 0; X < MAX_X_SIZE; ++X)
		{
			if (PlayerX == X && PlayerY == Y)
			{
				cout << PlayerShape << " ";
			}
			else if (MonsterX == X && MonsterY == Y)
			{
				cout << MonsterShape << " ";
			}
			else
			{
				cout << MapData[Map[Y][X]] << " ";
			}
		}
		cout << endl;
	}
}

void Tick()
{
	if (MonsterTickCount % MonterExcuteMoveTick == 0)
	{
		MonsterTickCount = 0;
		int Direction = rand() % 4; // 0 ~ 3

		if (Direction == 0)
		{
			NextMonsterY--;
		}
		else if (Direction == 1)
		{
			NextMonsterY++;
		}
		else if (Direction == 2)
		{
			NextMonsterX--;
		}
		else if (Direction == 3)
		{
			NextMonsterX++;
		}
	}

	//Predict
	if (0 == Map[NextPlayerY][NextPlayerX])
	{
		PlayerX = NextPlayerX;
		PlayerY = NextPlayerY;
	}

	if (0 == Map[NextMonsterY][NextMonsterX])
	{
		MonsterX = NextMonsterX;
		MonsterY = NextMonsterY;
	}

	//충돌 판정
	if (MonsterX == PlayerX && MonsterY == PlayerY)
	{
		//Battle
		//죽던가?
		bRunning = false;
	}

	MonsterTickCount++;
}
