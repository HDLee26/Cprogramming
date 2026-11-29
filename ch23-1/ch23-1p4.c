// 구조체 변수끼리 멤버를 스왑하는 함수 작성
// 구조체 변수끼리 대입 연산 가능
#include <stdio.h>

typedef struct point
{
	int x;
	int y;
} Point;

void swap_struct(Point* po1, Point* po2)
{
	Point tmp = *po1;
	*po1 = *po2;
	*po2 = tmp;
}

int main(void)
{
	Point pos1 = { 1, 2 };
	Point pos2 = { -1, -2 };

	puts("교환 전");
	printf("pos1 (%d, %d) | pos2 (%d, %d) \n", pos1.x, pos1.y, pos2.x, pos2.y);
	printf("pos1 (%p, %p) | pos2 (%p, %p) \n", &pos1.x, &pos1.y, &pos2.x, &pos2.y);
	swap_struct(&pos1, &pos2);
	puts("교환 후");
	printf("pos1 (%d, %d) | pos2 (%d, %d) \n", pos1.x, pos1.y, pos2.x, pos2.y);
	printf("pos1 (%p, %p) | pos2 (%p, %p) \n", &pos1.x, &pos1.y, &pos2.x, &pos2.y);

	return 0;
}
