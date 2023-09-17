#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <conio.h>
#include <malloc.h>
#include <Windows.h>
#include <stdlib.h>
#include <time.h>

#define UP 72
#define LEFT 75
#define RIGHT 77
#define DOWN 80

#pragma region Tool & WinAPI
void Typing(unsigned int speed, const char* content);
void SetPosition(int x, int y);
void SetColor(int color);
void HideCursor();
void showCursor();
#pragma endregion

#pragma region Enum
enum Color
{
	BLACK,
	BLUE,
	GREEN,
	CYAN,
	RED,
	MAGENTA,
	BROWN,
	LIGHTGRAY,
	DARKGRAY,
	LIGHTBLUE,
	LIGHTGREEN,
	LIGHTCYAN,
	LIGHTRED,
	LIGHTMAGENTA,
	YELLOW,
	WHITE,
};

enum Value
{
	PLAYER,
	VIICHAN,
	LILPA,
	INE,
	JURURU,
	JINGBURGER,
	GOSEGU,
};

enum Scene
{
	LOGO,
	PLAYERCHOICE,
	GAME,
	EXIT,
	MENU,
	FIGHT,
	INVENTORY,
	SHOP,
};

enum Job
{
	AD,
	AP,
};

enum Game
{
	GAMEFIGHT,
	GAMEINVENTORY,
	GAMESHOP,
	GAMEEXIT,
};

enum Fight
{
	FIGHTATTACK,
	FIGHTSKILL,
	FIGHTRUN,
};

#pragma endregion
Scene currentScene;

struct Weapon
{
	int value;
	float Hp;
	float ATK;
	float DEF;
	int Mana;
};

struct Mob
{
	int value = 0;
	float Hp = 100;
	float ATK = 10;
	float DEF = 8;
	float GrowHp;
	float GrowATK;
	float GrowDEF;
};

struct Player
{
	const char* name = nullptr;
	float Hp;
	float ATK;
	float DEF;
	int Mana;
	int Max;
	float GrowHp;
	float GrowATK;
	float GrowDEF;
};

struct Obj
{
	int x;
	int y;
	Color color;
	const char* shape;
};

#pragma region Weapon
Weapon weapon[13]; // 함수 만들어서 초기화 시키기
int WeaponValue = 0;

#pragma endregion


#pragma region Logo
const char* logoImg[10];
const char* logoMsg;
void LogoInitialize();
void LogoProgress();
void LogoRender();
void LogoRelease();

#pragma endregion

#pragma region Player
Job job;
Value value;

Obj* players[6] = {};
Obj* playerArrow = nullptr;
const char* playerchoiceImg[11];

int Level = 1;
int EXP = 0;
int levelup[5] = { 100,150,250,350,500 };

Player* player;
void PlayerInitialize(); // 플레이어 초기화
void PlayerChoice(); // 플레이어 선택창 UI
void PlayerProgress();
void PlayerRender();
void PlayerRelease();
#pragma endregion

#pragma region Game
Game currentGame;
Obj* games[4];
Obj* gameArrow=nullptr;
int GameValue = 0;

const char* GameImg1[5];
const char* GameImg2[6];
const char* GameImg3[5];
const char* GameImg4[15];
const char* GameImg5[20];
const char* GameMsg;

void GameInitialize();
void GameProgress();
void GameRender();
void GameRelease();
#pragma endregion

char key;
int input;

int Mode = 0;

#pragma region Fight
Fight currentFight;

Mob mob[12]; // 함수 만들어서 초기화 시키기

Obj* fights[3];
Player* playerObj = nullptr;
Obj* fightArrow = nullptr;
Mob* MobObj = nullptr;

void FightInitialize();
void FightProgress();
void FightRender();
void FightRelease();

int MobRand; // MobLevelRand,ExpRand(레벨에 따라 흭득량다르게),GoldRand(레벨에 따라) 만들기
int MobLevelRand;
int ExpRand;
int GoldRand;
bool MobBoss;
#pragma endregion


void InventoryInitialize();
void InventoryProgress();
void InventoryRender();
void InventoryRelease();

void ShopInitialize();
void ShopProgress();
void ShopRender();
void ShopRelease();

void WeaponInitialize();
void EnemyInitialize();

int Gold = 0;
const char* BackGrounds[29];

void BackGround(int color);
void GameImg();

int main()
{
	system("title Isegye");
	HideCursor();
	currentScene = LOGO;

	LogoInitialize();
	while (true)
	{
		system("cls");

		switch (currentScene)
		{
		case LOGO:
			LogoRender();
			LogoProgress();
			break;
		case PLAYERCHOICE:
			// PlayerChoice();
			PlayerRender();
			PlayerProgress();
			break;
		case GAME:
			GameRender();
			GameProgress();
			break;
		case EXIT:

			break;
		case MENU:
			break;
		case FIGHT:
			FightRender();
			FightProgress();
			break;
		case INVENTORY:
			InventoryRender();
			InventoryProgress();
			break;
		case SHOP:
			ShopRender();
			ShopProgress();
			break;

		default:
			break;
		}
	}
	// 스토리 설명
	Typing(80, "Isegye idol Text RPG - Fan Made By Kim-dong-ju \n");
	Sleep(1000);

	Typing(10, "게임을 시작합니다.\n");

	free(player);
	return 0;
}







#pragma region Logo
void LogoInitialize()
{
	logoImg[0] = ".....           RRRRRR   PPPPPP   GGGGGG            ........";
	logoImg[1] = ".....           R     R  P     P  G                 ........";
	logoImg[2] = ".....           R     R  P     P  G                 ........";
	logoImg[3] = ".....           RRRRRR   PPPPPP   G                 ........";
	logoImg[4] = ".....           R     R  P        G   GG            ........";
	logoImg[5] = ".....           R     R  P        G    G            ........";
	logoImg[6] = ".....           R     R  P        GGGGGG            ........";
	logoImg[7] = ".....                                               ........";
	logoImg[8] = ".....                                               ........";
	logoImg[9] = "....................  by kim-dong-ju  ......................";

	logoMsg = "Press Enter";

	input = 0;
}
void LogoProgress()
{
	while (1)
	{
		if (input == -2)
		{
			exit(0);
		}
		if (_kbhit()) // 키보드 입력을 확인하는 함수
		{
			key = _getch(); // 방향키 입력 시 224 00이 들어오게 되므로 앞에 있는 값 224를 삭제합니다.

			if (key == -32)
			{
				key = _getch();
			}

			if (key == 13)
			{
				break;
			}
			if (key == 59)
			{
				if (input > 0)
				{
					SetPosition(20, 0);
					Mode = 1;
					SetColor(LIGHTGRAY);
					printf("  ※ 개발자 모드가 켜졌습니다.     ");
				}
				else
				{
					SetPosition(20, 0);
					printf("※ 게임 모드 설정이 켜졌습니다.");
				}
				SetColor(WHITE);
				if (input > 0)
				{
					SetPosition(25, 1);
					printf("TEST MODE ON  ");
				}
				else
				{
					SetPosition(25, 1);
					printf("SetColor(GREEN)");
				}
				SetPosition(26, 2);
				printf("Mode %d", Mode);
				if (input > 0)
				{
					SetPosition(18, 3);
					printf("개발자 모드를 종료하실려면 F2를 누르세요.");
				}
				else
				{
					SetPosition(20, 3);
					printf("게임을 종료하려면 F2를 누르세요");
				}
				input++;
			}
			if (key == 60)
			{
				if (input > 1)
				{
					Mode = 0;
					SetPosition(20, 0);
					printf("                                      ");
					SetPosition(25, 1);
					printf("                                      ");
					SetPosition(26, 2);
					printf("                                      ");
					SetPosition(18, 3);
					printf("                                          ");
					input = 0;
				}
				else if (input == 1)
				{
					input = -2;
				}
			}
		}

		
	}
	LogoRelease();
	currentScene = PLAYERCHOICE;
	PlayerInitialize();
}
void LogoRender()
{
	SetColor(YELLOW);
	for (int i = 0; i < 10; i++)
	{
		SetPosition(14, 5 + i);
		printf(logoImg[i]);
	}


	SetColor(WHITE);
	SetPosition(25, 23);
	printf(logoMsg);
}
void LogoRelease()
{

}

#pragma endregion

#pragma region Player

void PlayerInitialize()
{
	playerchoiceImg[0]  = ".....    M       M   EEEEEEEE   M       M           ........";
	playerchoiceImg[1]  = ".....    MM     MM   E          MM     MM           ........";
	playerchoiceImg[2]  = ".....    M M   M M   EEEEEEEE   M M   M M           ........";
	playerchoiceImg[3]  = ".....    M  M M  M   E          M  M M  M           ........";
	playerchoiceImg[4]  = ".....    M   M   M   EEEEEEEE   M   M   M           ........";
	playerchoiceImg[5]  = ".....                                               ........";
	playerchoiceImg[6]  = ".....         BBBBBBB    EEEEEEEE    RRRRRRR        ........";
	playerchoiceImg[7]  = ".....         B      B   E           R      R       ........";
	playerchoiceImg[8]  = ".....         BBBBBBB    EEEEEEEE    RRRRRRR        ........";
	playerchoiceImg[9]  = ".....         B      B   E           R      R       ........";
	playerchoiceImg[10] = ".....         BBBBBBB    EEEEEEEE    R      R       ........";

	player = (Player*)malloc(sizeof(Player));
	value = PLAYER;
	player->Hp = 100;
	player->ATK = 10;
	player->DEF = 8;
	player->Mana = 0;
	player->Max = 10;

	players[0] = (Obj*)malloc(sizeof(Obj));
	players[0]->x = 17;
	players[0]->y = 17;
	players[0]->color = YELLOW;
	players[0]->shape = "[ VIICHAN ]";

	players[1] = (Obj*)malloc(sizeof(Obj));
	players[1]->x = 36;
	players[1]->y = 17;
	players[1]->color = WHITE;
	players[1]->shape = "[  LILPA  ]";

	players[2] = (Obj*)malloc(sizeof(Obj));
	players[2]->x = 17;
	players[2]->y = 21;
	players[2]->color = WHITE;
	players[2]->shape = "[  I N E  ]";

	players[3] = (Obj*)malloc(sizeof(Obj));
	players[3]->x = 36;
	players[3]->y = 21;
	players[3]->color = WHITE;
	players[3]->shape = "[  JURURU  ]";

	players[4] = (Obj*)malloc(sizeof(Obj));
	players[4]->x = 17;
	players[4]->y = 25;
	players[4]->color = WHITE;
	players[4]->shape = "[ JINGBURGER ]";

	players[5] = (Obj*)malloc(sizeof(Obj));
	players[5]->x = 36;
	players[5]->y = 25;
	players[5]->color = WHITE;
	players[5]->shape = "[  GOSEGU  ]";

	playerArrow= (Obj*)malloc(sizeof(Obj));
	playerArrow->x = 15;
	playerArrow->y = 17;
	playerArrow->color = YELLOW;
	playerArrow->shape = "▶";

	input = NULL;
	value = VIICHAN;
}
void PlayerProgress()
{
	while (1)
	{
		if (input == 1)
		{
			break;
		}

		if (_kbhit()) // 키보드 입력을 확인하는 함수
		{
			key = _getch(); // 방향키 입력 시 224 00이 들어오게 되므로 앞에 있는 값 224를 삭제합니다.

			if (key == -32)
			{
				key = _getch();
			}

			if (key == UP)
			{
				if (playerArrow->y > players[0]->y)
				{
					playerArrow->y -= 4;
					int index = value;
					index -= 2;
					value = (Value)index;

					for (int i = 0; i < 6; i++)
					{
						players[i]->color = WHITE;
					}

					players[index - 1]->color = YELLOW;
					break;
				}
				else
				{
					playerArrow->y += 8;
					int index = value;
					index += 4;
					value = (Value)index;

					for (int i = 0; i < 6; i++)
					{
						players[i]->color = WHITE;
					}

					players[index - 1]->color = YELLOW;
					break;
				}
			}
			else if (key == LEFT)
			{
				if (playerArrow->x > players[0]->x)
				{
					playerArrow->x -= 19;
					int index = value;
					index--;
					value = (Value)index;

					for (int i = 0; i < 6; i++)
					{
						players[i]->color = WHITE;
					}

					players[index - 1]->color = YELLOW;
					break;
				}
				else 
				{
					playerArrow->x += 19;
					int index = value;
					index++;
					value = (Value)index;

					for (int i = 0; i < 6; i++)
					{
						players[i]->color = WHITE;
					}

					players[index - 1]->color = YELLOW;
					break;
				}
			}
			else if (key == RIGHT)
			{
				if (playerArrow->x < players[5]->x - 10)
				{
					playerArrow->x += 19;
					int index = value;
					index++;
					value = (Value)index;

					for (int i = 0; i < 6; i++)
					{
						players[i]->color = WHITE;
					}

					players[index - 1]->color = YELLOW;
					break;
				}
				else 
				{
					playerArrow->x -= 19;
					int index = value;
					index--;
					value = (Value)index;

					for (int i = 0; i < 6; i++)
					{
						players[i]->color = WHITE;
					}

					players[index - 1]->color = YELLOW;
					break;
				}
			}
			else if (key == DOWN)
			{
				if (playerArrow->y < players[5]->y)
				{
					playerArrow->y += 4;
					int index = value;
					index += 2;
					value = (Value)index;

					for (int i = 0; i < 6; i++)
					{
						players[i]->color = WHITE;
					}

					players[index - 1]->color = YELLOW;
					break;
				}
				else 
				{
					playerArrow->y -= 8;
					int index = value;
					index -= 4;
					value = (Value)index;

					for (int i = 0; i < 6; i++)
					{
						players[i]->color = WHITE;
					}

					players[index - 1]->color = YELLOW;
					break;
				}
			}

			if (key == 13)
			{
				input = 1;
				switch (value)
				{
				case VIICHAN:
				{
					job = AD;
					player->name = "비챤";
					player->Hp = 120;
					player->ATK = 12;
					player->DEF = 9;
					player->Mana = 0;
					player->Max = 30;
					player->GrowHp = 60;
					player->GrowATK = 4.3;
					player->GrowDEF = 2.3;
					break;
				}
				case LILPA:
				{
					job = AP;
					player->name = "릴파";
					player->Hp = 100;
					player->ATK = 10;
					player->DEF = 8;
					player->Mana = 30;
					player->Max = 80;
					player->GrowHp = 47;
					player->GrowATK = 4.7;
					player->GrowDEF = 2.1;

					break;
				}
				case INE:
				{
					job = AP;
					player->name = "아이네";
					player->Hp = 100;
					player->ATK = 8;
					player->DEF = 8;
					player->Mana = 60;
					player->Max = 100;
					player->GrowHp = 52;
					player->GrowATK = 3.3;
					player->GrowDEF = 4.1;

					break;
				}
				case JURURU:
				{
					job = AP;
					player->name = "주르르";
					player->Hp = 80;
					player->ATK = 14;
					player->DEF = 8;
					player->Mana = 40;
					player->Max = 70;
					player->GrowHp = 39;
					player->GrowATK = 5.7;
					player->GrowDEF = 2.1;

					break;
				}
				case JINGBURGER:
				{
					job = AD;
					player->name = "징버거";
					player->Hp = 120;
					player->ATK = 10;
					player->DEF = 12;
					player->Mana = 60;
					player->Max = 70;
					player->GrowHp = 64;
					player->GrowATK = 2.9;
					player->GrowDEF = 4.4;

					break;
				}
				case GOSEGU:
				{
					job = AD;
					player->name = "고세구";
					player->Hp = 100;
					player->ATK = 4;
					player->DEF = 8;
					player->Mana = 0;
					player->Max = 10;
					player->GrowHp = 33;
					player->GrowATK = 3.6;
					player->GrowDEF = 3.4;
					break;
				}
				default:
					break;
				}
			}

			
		}

	}
	if (input == 1)
	{
		system("cls");
		SetColor(DARKGRAY);
		printf("경고 - 한 번 선택하면 되돌릴 수 없습니다 !\n");
		SetColor(WHITE);
		printf("value 값 : %d\n", value);
		printf("이름 : %s\n", player->name);
		printf("직업 : ");
		if (job == AD)
		{
			SetColor(CYAN);
			printf("전사\n");

		}
		else if (job == AP)
		{
			SetColor(MAGENTA);
			printf("마법사\n");
		}
		SetColor(WHITE);
		printf("체력 : %0.2f\n", player->Hp);
		printf("공격력 : %0.2f\n", player->ATK);
		printf("방어력 : %0.2f\n", player->DEF);
		printf("마나 : %d/%d\n", player->Mana, player->Max);
		printf("선택하려면 1 아니면 2를 반환하십시오.\n");
		printf(">>");
		showCursor();
		SetColor(LIGHTMAGENTA);
		scanf("%d", &input);
		SetColor(WHITE);

		while (1)
		{
			switch (input)
			{
			case 1:
				break;
			case 2:
				break;
			default:
				printf("제대로 된 값을 입력해주세요.\n");
				break;
			}
			if (input == 1 || input == 2)
			{
				break;
			}
			printf(">>");
			scanf("%d", &input);
		}
		HideCursor();
		if (input == 1)
		{
			PlayerRelease();
			currentScene = GAME;
			GameInitialize();

			// GameInitilize();
		}
		else if (input == 2)
		{
			key = 0;
			// PlayerRelease();
			// free(player);
			// PlayerInitialize();
			// PlayerRender();
			// PlayerProgress();
		}
	}
}

void PlayerRender()
{
	SetColor(GREEN);
	if (Mode == 1)
	{
		SetPosition(3, 0);
		printf("value : %d", value);
	}
	
	SetColor(YELLOW);
	for (int i = 0; i < 11; i++)
	{
		SetPosition(14, 2 + i);
		printf(playerchoiceImg[i]);
	}

	for (int i = 0; i < 6; i++)
	{
		SetPosition(players[i]->x, players[i]->y);
		SetColor(players[i]->color);
		printf(players[i]->shape);
	}

	SetColor(playerArrow->color);
	SetPosition(playerArrow->x, playerArrow->y);
	printf(playerArrow->shape);

	if (Mode == 1)
	{
		SetColor(GREEN);
		SetPosition(40, 40);
		printf("%d", value);
	}
}

// Player 구조체는 초기화 해당되지 않습니다.
void PlayerRelease()
{
	for (int i = 0; i < 6; i++)
	{
		if (players[i] != nullptr)
		{
			free(players[i]);
		}
	}

	if (playerArrow != nullptr)
	{
		free(playerArrow);
		playerArrow = nullptr;
	}
}

#pragma endregion

void GameInitialize()
{

		games[0] = (Obj*)malloc(sizeof(Obj));
		games[0]->x = 4;
		games[0]->y = 24;
		games[0]->color = LIGHTBLUE;
		games[0]->shape = "[ 탐험시작 ]";

		games[1] = (Obj*)malloc(sizeof(Obj));
		games[1]->x = 13;
		games[1]->y = 24;
		games[1]->color = WHITE;
		games[1]->shape = "[ 인벤토리 ]";

		games[2] = (Obj*)malloc(sizeof(Obj));
		games[2]->x = 23;
		games[2]->y = 24;
		games[2]->color = WHITE;
		games[2]->shape = "[ 상점 ]";

		games[3] = (Obj*)malloc(sizeof(Obj));
		games[3]->x = 31;
		games[3]->y = 24;
		games[3]->color = WHITE;
		games[3]->shape = "[ 게임 종료 ]";

		gameArrow = (Obj*)malloc(sizeof(Obj));
		gameArrow->x = 2;
		gameArrow->y = 24;
		gameArrow->color = LIGHTBLUE;
		gameArrow->shape = "▶";

		currentGame = GAMEFIGHT;

		input = -1;
}
void GameProgress()
{
	while (1)
	{	
		if (input == 1)
		{
			break;
		}

		if (_kbhit())
		{
			key = _getch();

			if (key == -32)
				{
					key = _getch();
				}

			if (key == RIGHT)
				{
					if (gameArrow->x < games[3]->x - 5)
					{
						gameArrow->x += 9;
						int index = currentGame;
						index++;
						currentGame = (Game)index;

						for (int i = 0; i < 4; i++)
						{
							games[i]->color = WHITE;
						}

						games[index]->color = LIGHTBLUE;
						break;
					}
				}
			if (key == LEFT)
				{
					if (gameArrow->x > games[0]->x)
					{
						gameArrow->x -= 9;
						int index = currentGame;
						index--;
						currentGame = (Game)index;

						for (int i = 0; i < 4; i++)
						{
							games[i]->color = WHITE;
						}

						games[index]->color = LIGHTBLUE;
						break;
					}
				}
			if (key == 13)
			{
				input = 1;
				switch (currentGame)
				{
				case GAMEFIGHT:
					GameRelease();
					currentScene = FIGHT;
					FightInitialize();
					break;
				case GAMEINVENTORY:
					break;
				case GAMESHOP:
					break;
				case GAMEEXIT:
					break;
				default:
					break;
				}
			}
		}
	
	}
}
void GameRender()
{
	if (currentScene != GAME)
	{
		return;
	}
	GameImg();

#pragma region 플레이어 상태 표시

	SetPosition(3, 2);
	SetColor(LIGHTBLUE);
	printf("PLAYER");

	SetPosition(5, 3);
	SetColor(LIGHTRED);
	printf("HP");
	SetPosition(5, 4);
	SetColor(LIGHTGREEN);
	printf("%0.0f", player->Hp);

	SetPosition(10, 3);
	SetColor(LIGHTRED);
	printf("LEVEL");
	SetPosition(10, 4);
	SetColor(LIGHTGREEN);
	printf("%d", Level);

	SetPosition(14, 3);
	SetColor(LIGHTRED);
	printf("EXP");
	SetPosition(14, 4);
	SetColor(LIGHTGREEN);
	printf("%d/%d", EXP, levelup[Level - 1]);

	SetPosition(18, 3);
	SetColor(LIGHTRED);
	printf("MP");
	SetPosition(18, 4);
	SetColor(LIGHTBLUE);
	printf("%d/%d", player->Mana, player->Max);

	SetPosition(22, 3);
	SetColor(LIGHTRED);
	printf("ATK");
	SetPosition(22, 4);
	SetColor(LIGHTGREEN);
	printf("%0.0f", player->ATK);

	SetPosition(26, 3);
	SetColor(LIGHTRED);
	printf("DEF");
	SetPosition(26, 4);
	SetColor(LIGHTGREEN);
	printf("%0.0f", player->DEF);

	SetPosition(31, 3);
	SetColor(LIGHTRED);
	printf("WEAPON");
	SetPosition(31, 4);
	SetColor(LIGHTGREEN);
	printf("TEST");

	SetPosition(36, 3);
	SetColor(LIGHTRED);
	printf("GOLD");
	SetPosition(36, 4);
	SetColor(LIGHTGREEN);
	printf("TEST");
#pragma endregion

#pragma region 플레이어 정보 프레임 초기화

	SetPosition(45, 3);
	SetColor(WHITE);
	printf("이름 - %s", player->name);
#pragma region 직업
	SetPosition(45, 4);
	printf("직업 - ");
	if (job == AD)
	{
		SetColor(CYAN);
		printf("전사\n");

	}
	else if (job == AP)
	{
		SetColor(MAGENTA);
		printf("마법사\n");
	}
#pragma endregion

#pragma region 스킬
	SetColor(WHITE);
	SetPosition(45, 5);
	printf("스킬 - ");
	if (value == VIICHAN)
	{
		printf("투지");
	}
	else if (value == LILPA)
	{
		printf("심판");
	}
	else if (value == INE)
	{
		printf("부름");
	}
	else if (value == JURURU)
	{
		printf("매혹");
	}
	else if (value == JINGBURGER)
	{
		printf("저항");
	}
	else if (value == GOSEGU)
	{
		printf("시련");
	}
#pragma endregion

#pragma region 패시브
	SetPosition(45, 6);
	printf("패시브 - ");
	if (value == VIICHAN)
	{
		printf("능숙");
	}
	else if (value == LILPA)
	{
		printf("흡혈");
	}
	else if (value == INE)
	{
		printf("주문");
	}
	else if (value == JURURU)
	{
		printf("본심");
	}
	else if (value == JINGBURGER)
	{
		printf("견고");
	}
	else if (value == GOSEGU)
	{
		printf("의지");
	}
#pragma endregion

#pragma endregion

#pragma region 적 표시
	SetPosition(3, 7);
	SetColor(RED);
	printf("EMEMY");

	SetPosition(6, 8);
	SetColor(LIGHTRED);
	printf("HP");
	SetPosition(6, 9);
	SetColor(LIGHTGREEN);
	printf("%0.0f", player->Hp);

	SetPosition(11, 8);
	SetColor(LIGHTRED);
	printf("LEVEL");
	SetPosition(11, 9);
	SetColor(LIGHTGREEN);
	printf("%d", Level);

	SetPosition(16, 8);
	SetColor(LIGHTRED);
	printf("EXP");
	SetPosition(16, 9);
	SetColor(LIGHTGREEN);
	printf("%d/%d", EXP, levelup[Level - 1]);

	SetPosition(21, 8);
	SetColor(LIGHTRED);
	printf("MP");
	SetPosition(21, 9);
	SetColor(LIGHTBLUE);
	printf("%d/%d", player->Mana, player->Max);

	SetPosition(26, 8);
	SetColor(LIGHTRED);
	printf("WEAPON");
	SetPosition(26, 9);
	SetColor(LIGHTGREEN);
	printf("TEST");

	SetPosition(31, 3);
	SetColor(LIGHTRED);
	printf("GOLD");
	SetPosition(31, 4);
	SetColor(LIGHTGREEN);
	printf("TEST");
#pragma endregion



#pragma region 메인 화면 UI 초기화
	SetColor(WHITE);
	for (int i = 0; i < 4; i++)
	{
		SetPosition(games[i]->x, games[i]->y);
		SetColor(games[i]->color);
		printf(games[i]->shape);
	}

	SetPosition(gameArrow->x, gameArrow->y);
	SetColor(gameArrow->color);
	printf(gameArrow->shape);
	if (Mode == 1)
	{
		SetColor(GREEN);
		printf("%d", currentGame);
	}
	SetColor(GREEN);
	if (Mode == 1)
	{
		SetPosition(2, 1);
		printf("currentGame : %d", currentGame);
	}
#pragma endregion


}
void GameRelease()
{
	for (int i = 0; i < 4; i++)
	{
		if (games[i] != nullptr)
		{
			free(games[i]);
		}
	}

	if (gameArrow != nullptr)
	{
		free(gameArrow);
		gameArrow = nullptr;
	}
}



void GameImg()
{
	GameImg1[0] = "┌────────────────────────────────────────────────────────────────────────────────┐";
	GameImg1[1] = "│                                                                                │";
	GameImg1[2] = "│                                                                                │";
	GameImg1[3] = "│                                                                                │";
	GameImg1[4] = "└────────────────────────────────────────────────────────────────────────────────┘";
	GameImg2[0] = "┌───────────────────────────────┐";
	GameImg2[1] = "│                               │";
	GameImg2[2] = "│                               │";
	GameImg2[3] = "│                               │";
	GameImg2[4] = "│                               │";
	GameImg2[5] = "└───────────────────────────────┘";
	GameImg3[0] = "┌────────────────────────────────────────────────────────────────────────────────┐";
	GameImg3[1] = "│                                                                                │";
	GameImg3[2] = "│                                                                                │";
	GameImg3[3] = "│                                                                                │";
	GameImg3[4] = "└────────────────────────────────────────────────────────────────────────────────┘";

	GameImg4[0] = "┌────────────────────────────────────────────────────────────────────────────────┐";
	GameImg4[1] = "│                                                                                │";
	GameImg4[2] = "│                                                                                │";
	GameImg4[3] = "│                                                                                │";
	GameImg4[4] = "│                                                                                │";
	GameImg4[5] = "│                                                                                │";
	GameImg4[6] = "│                                                                                │";
	GameImg4[7] = "│                                                                                │";
	GameImg4[8] = "│                                                                                │";
	GameImg4[9] = "│                                                                                │";
	GameImg4[10] = "│┌──────────────────────────────────────────────────────────────────────────────┐│";
	GameImg4[11] = "││                                                                              ││";
	GameImg4[12] = "││                                                                              ││";
	GameImg4[13] = "│└──────────────────────────────────────────────────────────────────────────────┘│";
	GameImg4[14] = "└────────────────────────────────────────────────────────────────────────────────┘";
	GameImg5[0] = "┌─────────────────────────────────┐";
	GameImg5[1] = "│                                 │";
	GameImg5[2] = "│                                 │";
	GameImg5[3] = "│                                 │";
	GameImg5[4] = "│                                 │";
	GameImg5[5] = "│                                 │";
	GameImg5[6] = "│                                 │";
	GameImg5[7] = "│                                 │";
	GameImg5[8] = "│                                 │";
	GameImg5[9] = "│                                 │";
	GameImg5[10] = "│                                 │";
	GameImg5[11] = "│                                 │";
	GameImg5[12] = "│                                 │";
	GameImg5[13] = "│                                 │";
	GameImg5[14] = "│                                 │";
	GameImg5[15] = "│                                 │";
	GameImg5[16] = "│                                 │";
	GameImg5[17] = "│                                 │";
	GameImg5[18] = "│                                 │";
	GameImg5[19] = "└─────────────────────────────────┘";

	BackGround(YELLOW);

	SetColor(WHITE);
	for (int i = 0; i < 5; i++)
	{
		SetPosition(1, i + 2);
		printf(GameImg1[i]);
	}

	for (int i = 0; i < 6; i++)
	{
		SetPosition(43, i + 2);
		printf(GameImg2[i]);
	}
;
	for (int i = 0; i < 5; i++)
	{
		SetPosition(1, i + 7);
		printf(GameImg3[i]);
	}

	for (int i = 0; i < 15; i++)
	{
		SetPosition(1, i + 13);
		printf(GameImg4[i]);
	}

	for (int i = 0; i < 20; i++)
	{
		SetPosition(42, i + 8);
		printf(GameImg5[i]);
	}
}

void FightInitialize()
{
	srand((unsigned)time(NULL));
	 // MobLevelRand,ExpRand(레벨에 따라 흭득량다르게),GoldRand(레벨에 따라) 만들기
	MobRand = rand() % 12;
	if (Level != 1)
	{
		MobLevelRand = Level + (rand() % 3 - 1);
		if (Mode == 1)
		{
			SetPosition(1, 0);
			printf("Level-1,MobLevelRand = Level + (rand() % 3 - 1)");
		}
	}
	else
	{
		MobLevelRand = Level + (rand() % 2);
		if (Mode == 1)
		{
			SetPosition(1, 0);
			printf("Level-1,MobLevelRand = Level + (rand() % 2 - 1)");
		}
	}
	ExpRand = rand() % 9;
	GoldRand = rand() % 9;
	
	// MobLevelRand = 2;
	// MobRand = 1;
	EnemyInitialize();
	MobObj = (Mob*)malloc(sizeof(Mob));
	MobObj->value = mob[MobRand].value;
	MobObj->Hp = mob[MobRand].Hp;
	MobObj->ATK = mob[MobRand].ATK;
	MobObj->DEF = mob[MobRand].DEF;
	MobObj->GrowHp = mob[MobRand].GrowHp;
	MobObj->GrowATK = mob[MobRand].GrowATK;
	MobObj->GrowDEF = mob[MobRand].GrowDEF;

	MobObj->Hp = MobObj->Hp + (MobObj->GrowHp * (MobLevelRand - 1));
	MobObj->ATK = MobObj->ATK + (MobObj->GrowATK * (MobLevelRand - 1));
	MobObj->DEF = MobObj->DEF + (MobObj->GrowDEF * (MobLevelRand - 1));

	fights[0] = (Obj*)malloc(sizeof(Obj));
	fights[0]->x = 4;
	fights[0]->y = 24;
	fights[0]->color = LIGHTBLUE;
	fights[0]->shape = "[  공 격  ]";

	fights[1] = (Obj*)malloc(sizeof(Obj));
	fights[1]->x = 18;
	fights[1]->y = 24;
	fights[1]->color = WHITE;
	fights[1]->shape = "[  스 킬  ]";

	fights[2] = (Obj*)malloc(sizeof(Obj));
	fights[2]->x = 33;
	fights[2]->y = 24;
	fights[2]->color = WHITE;
	fights[2]->shape = "[  도 망  ]";

	fightArrow = (Obj*)malloc(sizeof(Obj));
	fightArrow->x = 2;
	fightArrow->y = 24;
	fightArrow->color = LIGHTBLUE;
	fightArrow->shape = "▶";

	playerObj = (Player*)malloc(sizeof(Player));
	playerObj = player;

	currentFight = FIGHTATTACK;

}
void FightProgress()
{
	while (1)
	{
		if (input == 2)
		{
			break;
		}

		if (_kbhit())
		{
			key = _getch();

			if (key == -32)
			{
				key = _getch();
			}

			if (key == RIGHT)
			{
				if (fightArrow->x < fights[2]->x - 5)
				{
					fightArrow->x += 14;
					int index = currentFight;
					index++;
					currentFight = (Fight)index;

					for (int i = 0; i < 3; i++)
					{
						fights[i]->color = WHITE;
					}

					fights[index]->color = LIGHTBLUE;
					break;
				}
			}
			if (key == LEFT)
			{
				if (fightArrow->x > fights[0]->x)
				{
					fightArrow->x -= 14;
					int index = currentFight;
					index--;
					currentFight = (Fight)index;

					for (int i = 0; i < 3; i++)
					{
						fights[i]->color = WHITE;
					}

					fights[index]->color = LIGHTBLUE;
					break;
				}
			}
			if (key == 13)
			{
				input = 1;
				switch (currentFight)
				{
				case FIGHTATTACK:
					break;
				case FIGHTSKILL:
					break;
				case FIGHTRUN:
					break;
				default:
					break;
				}
			}
		}

	}
}
void FightRender()
{
	GameImg();
	SetColor(WHITE);
	for (int i = 0; i < 3; i++)
	{
		SetPosition(fights[i]->x, fights[i]->y);
		SetColor(fights[i]->color);
		printf(fights[i]->shape);
	}

	SetPosition(fightArrow->x, fightArrow->y);
	SetColor(fightArrow->color);
	printf(fightArrow->shape);

	SetPosition(3, 2);
	SetColor(LIGHTBLUE);
	printf("PLAYER");

	SetPosition(5, 3);
	SetColor(LIGHTRED);
	printf("HP");
	SetPosition(4, 4);
	SetColor(LIGHTGREEN);
	printf("%0.0f/%0.0f",playerObj->Hp,player->Hp);

	SetPosition(10, 3);
	SetColor(LIGHTRED);
	printf("LEVEL");
	SetPosition(10, 4);
	SetColor(LIGHTGREEN);
	printf("%d", Level);

	SetPosition(14, 3);
	SetColor(LIGHTRED);
	printf("EXP");
	SetPosition(14, 4);
	SetColor(LIGHTGREEN);
	printf("%d/%d", EXP, levelup[Level - 1]);

	SetPosition(18, 3);
	SetColor(LIGHTRED);
	printf("MP");
	SetPosition(18, 4);
	SetColor(LIGHTBLUE);
	printf("%d/%d", player->Mana, player->Max);

	SetPosition(22, 3);
	SetColor(LIGHTRED);
	printf("ATK");
	SetPosition(22, 4);
	SetColor(LIGHTGREEN);
	printf("%0.0f", playerObj->ATK);

	SetPosition(26, 3);
	SetColor(LIGHTRED);
	printf("DEF");
	SetPosition(26, 4);
	SetColor(LIGHTGREEN);
	printf("%0.0f", playerObj->DEF);

	SetPosition(31, 3);
	SetColor(LIGHTRED);
	printf("WEAPON");
	SetPosition(31, 4);
	SetColor(LIGHTGREEN);
	if (weapon[WeaponValue].value == 0)
	{
		printf("없음.");
	}

	SetPosition(36, 3);
	SetColor(LIGHTRED);
	printf("GOLD");
	SetPosition(36, 4);
	SetColor(LIGHTGREEN);
	printf("%d", Gold);

#pragma region 적표시
	SetPosition(3, 7);
	SetColor(RED);
	printf("EMEMY");

	SetPosition(6, 8);
	SetColor(LIGHTRED);
	printf("HP");
	SetPosition(6, 9);
	SetColor(LIGHTGREEN);
	printf("%0.0f/%0.0f", MobObj->Hp, mob[MobRand].Hp + (mob[MobRand].GrowHp * (MobLevelRand - 1)));
	SetPosition(11, 8);
	SetColor(LIGHTRED);
	printf("LEVEL");
	SetPosition(11, 9);
	SetColor(LIGHTGREEN);
	printf("%d", MobLevelRand);
	
	SetPosition(16, 8);
	SetColor(LIGHTRED);
	printf("ATK");
	SetPosition(16, 9);
	SetColor(LIGHTGREEN);
	printf("%0.2f", MobObj->ATK);
	
	SetPosition(21, 8);
	SetColor(LIGHTRED);
	printf("DEF");
	SetPosition(21, 9);
	SetColor(LIGHTBLUE);
	printf("%0.2f", MobObj->DEF);
	
	SetPosition(26, 8);
	SetColor(LIGHTRED);
	printf("WEAPON");
	SetPosition(26, 9);
	SetColor(LIGHTGREEN);
	printf("TEST");


#pragma endregion

	if (Mode == 1)
	{
		SetColor(GREEN);
		printf("%d", currentFight);
	}
	SetColor(GREEN);
	if (Mode == 1)
	{
		SetPosition(2, 1);
		printf("currentGame : %d ", currentFight);
		SetPosition(11, 1);
		printf("MobRand : %d ", MobRand);
		SetPosition(18, 1);
		printf("MobLvRand : %d ", MobLevelRand);
		SetPosition(26, 1);
		printf("ExpRand : %d ", ExpRand);
		SetPosition(33, 1);
		printf("GoldRand : %d ", GoldRand);
	}
}
void FightRelease()
{

}


void InventoryInitialize()
{

}
void InventoryProgress()
{

}
void InventoryRender()
{

}
void InventoryRelease()
{

}

void ShopInitialize()
{

}
void ShopProgress()
{

}
void ShopRender()
{

}
void ShopRelease()
{

}

void EnemyInitialize()
{
	// 돚거 - 패시브를 사용 못하게 하는 몬스터
	mob[1].value = 1;
	mob[1].Hp = 60;
	mob[1].ATK = 6;
	mob[1].DEF = 3;
	mob[1].GrowHp = 47;
	mob[1].GrowATK = 2.3;
	mob[1].GrowDEF = 2;

	// 박쥐 - 공격을 하면 체력을 흡수합니다.
	mob[2].value = 2;
	mob[2].Hp = 50;
	mob[2].ATK = 11;
	mob[2].DEF = 3;
	mob[2].GrowHp = 30;
	mob[2].GrowATK = 6;
	mob[2].GrowDEF = 1.5;
	
	// 둘기 - 일정확률로 공격을 회피합니다.
	mob[3].value = 3;
	mob[3].Hp = 50;
	mob[3].ATK = 11;
	mob[3].DEF = 3;
	mob[3].GrowHp = 30;
	mob[3].GrowATK = 6;
	mob[3].GrowDEF = 1.5;

	// 고라니 - 일정확률로 공격을 반사합니다
	mob[4].value = 4;
	mob[4].Hp = 50;
	mob[4].ATK = 11;
	mob[4].DEF = 3;
	mob[4].GrowHp = 30;
	mob[4].GrowATK = 6;
	mob[4].GrowDEF = 1.5;

	// 똥강아지 - 매우 단단합니다
	mob[5].value = 5;
	mob[5].Hp = 50;
	mob[5].ATK = 11;
	mob[5].DEF = 3;
	mob[5].GrowHp = 30;
	mob[5].GrowATK = 6;
	mob[5].GrowDEF = 1.5;

	// 세균단 - 스킬 피해 감소 ( 10% ~ 40% )
	mob[5].value = 6;
	mob[5].Hp = 50;
	mob[5].ATK = 11;
	mob[5].DEF = 3;
	mob[5].GrowHp = 30;
	mob[5].GrowATK = 6;
	mob[5].GrowDEF = 1.5;

	// 비즈니스킴 - 보스 급
	// 설정 2 - 스킬 - : 시전 시 플레이어 체력을 30 % 깎습니다.(방어력 적용)   50 / 70 	7
	// 
	// 
	// 설정 1 - 스킬 - : 시전 시 플레이어 체력을 상대방의 공격력의 4배만큼 깎습니다.(고정피해) 50 / 90
	// 
	// 패시브 - 반사적 반응 : 자신보다 레벨이 낮거나 같은 사람에게는 1.5배의 피해를 입힙니다.
	mob[6].value = 7;
	mob[6].Hp = 50;
	mob[6].ATK = 11;
	mob[6].DEF = 3;
	mob[6].GrowHp = 30;
	mob[6].GrowATK = 6;
	mob[6].GrowDEF = 1.5;
}

#pragma region Tool

// Typing(속도," 할말 ");
void Typing(unsigned int speed, const char* content)
{
	int i = 0;

	while (content[i] != '\0')
	{
		printf("%c", content[i++]);
		fflush(stdout);
		Sleep(speed);
	}
}

void BackGround(int color)
{
	BackGrounds[0] = "┌──────────────────────────────────────────────────────────────────────────────────────────────────────────────────────┐";
	for (int i = 1; i < 28; i++)
	{
		BackGrounds[i] = "│                                                                                                                      │";
	}
	BackGrounds[28] = "└──────────────────────────────────────────────────────────────────────────────────────────────────────────────────────┘";
	SetColor(color);
	for (int i = 0; i < 29; i++)
	{
		printf(BackGrounds[i]);
	}
}

#pragma endregion

#pragma region WIN_API
//깜박깜박 거리는 커서 없애주는 함수
void HideCursor()
{
	CONSOLE_CURSOR_INFO info;
	info.dwSize = 1;
	info.bVisible = false;

	SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
}

void showCursor()
{
	CONSOLE_CURSOR_INFO info;
	info.dwSize = 1;
	info.bVisible = true;

	SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
}


//X,Y값 받아서 커서의 좌표를 이동시켜주는 함수
void SetPosition(int x, int y)
{
	COORD pos;
	pos.X = x * 2;
	pos.Y = y;

	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

//color값 받아서 색깔 바꿔주는 아이
void SetColor(int color)
{
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}
#pragma endregion