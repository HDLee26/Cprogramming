// 3점을 입력 받아 직각삼각형인지 판단하는 프로그램
// 이중 구조체 연습a

#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)

#include <stdio.h>

// 2차원 평면 상의 점
typedef struct dot2D
{
	double x, y;
} dot2D;

// 3개의 점을 갖는 삼각형
typedef struct triangle
{
	dot2D Dots[3];
} Triangle;

void inputDots(Triangle* tri, size_t n);
void showDots(const Triangle* tri, size_t n);
int isRAT(const Triangle* tri);  // Right-angle Triangle
double distanceSquared(const dot2D d1, const dot2D d2);

int main(void)
{
	Triangle tri = { { 0, 0 } };
	
	inputDots(&tri, 3);
	showDots(&tri, 3);
	if (isRAT(&tri))
		puts("직각삼각형O");
	else
		puts("직각삼각형X");
	return 0;
}
// 좌표 배열 이동하면서 x, y좌표 각각 입력 받아 저장
void inputDots(Triangle* tri, size_t n)
{
	for (size_t i = 0; i < n; i++)
	{
		printf("%zu번째 점 입력 (예시: 4, 5): ", i + 1);
		scanf("%lf, %lf", &tri->Dots[i].x, &tri->Dots[i].y);
	}
}
// 좌표 배열 이동하면서 x, y좌표 각각 출력
void showDots(const Triangle* tri, size_t n)
{
	for (size_t i = 0; i < n; i++)
		printf("%zu번째 점(x, y) : (%.2f, %.2f) \n", i + 1, tri->Dots[i].x, tri->Dots[i].y);
}

int isRAT(const Triangle* tri)
{
	// 각 변의 길이의 제곱을 저장함
	double AB, BC, CA;
	AB = distanceSquared(tri->Dots[0], tri->Dots[1]);
	BC = distanceSquared(tri->Dots[1], tri->Dots[2]);
	CA = distanceSquared(tri->Dots[2], tri->Dots[0]);

	return ((AB + BC == CA) || (BC + CA == AB) || (CA + AB == BC));
}
// 각 변의 길이 제곱을 구함
double distanceSquared(const dot2D d1, const dot2D d2)
{
	double dx = d1.x - d2.x;
	double dy = d1.y - d2.y;

	return dx * dx + dy * dy;
}
