#include "Engine.h"


class UEngine
{
public:
	void Run()
	{
		while (true)
		{
			Input();
			Tick();
			Render();
		}
	}

private:
	void Input();
	void Tick();
	void Render();
};

class Monster
{

};
class Player
{
public:
	void Move();
	void Attack(Monster Victim);
};

int main(int argc, char* argv[])
{
	Player MyPlayer;
	Monster VictimMonster;

	UEngine MyEngine;

	MyPlayer.Move();
	MyPlayer.Attack(VictimMonster);

	while (bRunning)
	{
		Input();
		Tick();
		Render();
	}

	return 0;
}
