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

//C++ compiler라서 지원됨.
struct FVector2D
{
	int X;
	int Y;
};

//c style struct 선언
typedef struct _CharacterInfo
{
	FVector2D Location;
	char Shape;
	int Attack;
	int HP;
	int Defence;
} FCharacterInfo;

FCharacterInfo PlayerInfo{ 1, 1, 'P', 30, 100, 10 };
FCharacterInfo MonsterInfo{ 8, 8, 'M', 30, 50, 5 };

int Key = 0;

//int PlayerX = 1;
//int PlayerY = 1;
//char PlayerShape = 'P';
//
//int MonsterX = 8;
//int MonsterY = 8;
//char MonsterShape = 'M';
int MonterExcuteMoveTick = 15;
int MonsterTickCount = 1;

int NextPlayerX = 0;
int NextPlayerY = 0;
int NextMonsterX = 0;
int NextMonsterY = 0;


//Declare
void Input();
void Render();
void Tick();

bool Battle();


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
	Key = 0;

	if (_kbhit())
	{
		Key = _getch();
		//Tick
		Key = tolower(Key);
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
			if (PlayerInfo.Location.X == X &&
				PlayerInfo.Location.Y == Y)
			{
				cout << PlayerInfo.Shape << " ";
			}
			else if (MonsterInfo.Location.X == X &&
				MonsterInfo.Location.Y == Y)
			{
				cout << MonsterInfo.Shape << " ";
			}
			else
			{
				cout << MapData[Map[Y][X]] << " ";
			}
		}
		cout << endl;
	}

	cout << MonsterInfo.Location.X << ", "
		<< MonsterInfo.Location.Y << endl;
}

void Tick()
{
	NextPlayerX = PlayerInfo.Location.X;
	NextPlayerY = PlayerInfo.Location.Y;
	NextMonsterX = MonsterInfo.Location.X;
	NextMonsterY = MonsterInfo.Location.Y;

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
		PlayerInfo.Location.X = NextPlayerX;
		PlayerInfo.Location.Y = NextPlayerY;
	}

	if (0 == Map[NextMonsterY][NextMonsterX])
	{
		MonsterInfo.Location.X = NextMonsterX;
		MonsterInfo.Location.Y = NextMonsterY;
	}

	//충돌 판정
	if (MonsterInfo.Location.X == PlayerInfo.Location.X &&
		MonsterInfo.Location.Y == PlayerInfo.Location.Y)
	{
		if (Battle())
		{
			//Respawn
		}
		else
		{
			bRunning = false;
		}
		//죽던가?
		//bRunning = false;
	}

	MonsterTickCount++;
}


void BattleInput();
bool BattleTick();
void BattleRender();
bool BattleEndPlay();

void Respawn()
{
	MonsterInfo.Location.X = rand() % 8 + 1;
	MonsterInfo.Location.Y = rand() % 8 + 1;
	MonsterInfo.HP = 50;

}


bool Battle()
{
	int Type = 0;

	//어제 했던 전투 구현
	while (PlayerInfo.HP > 0 && MonsterInfo.HP > 0)
	{
		BattleInput();
		BattleTick();
		BattleRender();
	}

	return BattleEndPlay();
}

void BattleInput()
{
	Key = 0;
	//Input
	Key = _getch();
}

bool BattleTick()
{
	float AddtiveEffect = 0.0f;

	if (Key == '1')
	{

	}
	else if (Key == '2')
	{
		AddtiveEffect = 0.3f;
	}
	else
	{
		return false;
	}


	float PlayerPecent = (float)(rand() % 100 + 1) / 100.0f;
	float MonsterPecent = (float)(rand() % 100 + 1) / 100.0f;

	//Tick
	float RealPercent = (1.0f - AddtiveEffect);
	float MonsterDamage = (PlayerInfo.Attack * PlayerPecent) * RealPercent;
	float PlayerDamage = (MonsterInfo.Attack * MonsterPecent) * RealPercent;

	MonsterInfo.HP -= (int)PlayerDamage;
	PlayerInfo.HP -= (int)MonsterDamage;


	PlayerInfo.HP = PlayerInfo.HP < 0 ? 0 : PlayerInfo.HP;
	MonsterInfo.HP = MonsterInfo.HP < 0 ? 0 : MonsterInfo.HP;

	return true;

}

void BattleRender()
{
	//Render
	system("cls");
	cout << "Player HP :" << PlayerInfo.HP << endl;
	cout << "Monster HP : " << MonsterInfo.HP << endl;
	cout << "1 : 공격, 2 : 방어 ?" << endl;
}

bool BattleEndPlay()
{
	bool bResult = false;
	if (PlayerInfo.HP == 0 && MonsterInfo.HP == 0)
	{
		cout << "You die." << endl;
	}
	else if (MonsterInfo.HP == 0)
	{
		cout << "Victory" << endl;
		bResult = true;
		Respawn();
	}
	else //PlayerHP = 0;
	{
		cout << "You die." << endl;
	}

	_getch();

	return bResult;
}