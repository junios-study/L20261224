#pragma once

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
