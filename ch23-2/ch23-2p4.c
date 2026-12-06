// 열거형 연습
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

typedef enum position
{
	Up = 1, Down, Left, Right
} Position;

void showCurrentPosition(Position current);

int main(void)
{
	Position direction = Up;

	while (1)
	{
		if ((direction != Up) && (direction != Down) && (direction != Left) && (direction != Right))
			break;

		showCurrentPosition(direction);
		fputs("이동방향 위(1) 아래(2) 왼쪽(3) 오른쪽(4): ", stdout);
		scanf("%d", &direction);
	}
	puts("종료");
	return 0;
}

void showCurrentPosition(Position current)
{
	switch (current)
	{
	case Up:
		puts("현재방향: 위");
		break;
	case Down:
		puts("현재방향: 아래");
		break;
	case Left:
		puts("현재방향: 왼쪽");
		break;
	case Right:
		puts("현재방향: 오른쪽");
		break;
	}
}
