// 3점을 입력 받아 직각삼각형인지 판단하는 프로그램
// 이중 구조체 연습b
// 변의 길이의 제곱을 배열에 넣었음

#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)

#include <stdio.h>
#include <math.h>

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
int isRAT(const Triangle* tri, size_t n);  // Right-angle Triangle
double distanceSquared(const dot2D d1, const dot2D d2);

int main(void)
{
	Triangle tri = { { 0, 0 } };

	inputDots(&tri, 3);
	showDots(&tri, 3);
	if (isRAT(&tri, 3))
		puts("직각삼각형O");
	else
		puts("직각삼각형X");
	return 0;
}

void inputDots(Triangle* tri, size_t n)
{
	for (size_t i = 0; i < n; i++)
	{
		printf("%zu번째 점 입력 (예시: 4, 5): ", i + 1);
		scanf("%lf, %lf", &tri->Dots[i].x, &tri->Dots[i].y);
	}
}

void showDots(const Triangle* tri, size_t n)
{
	for (size_t i = 0; i < n; i++)
		printf("%zu번째 점(x, y) : (%.2f, %.2f) \n", i + 1, tri->Dots[i].x, tri->Dots[i].y);
}

int isRAT(const Triangle* tri, size_t n)
{
	double sides[3];
	size_t longest = 0;

	for (size_t i = 0; i < n; i++)
	{	// 0, 1 -> 1, 2 -> 2, 0 돌아가면서 처리하기 위함
		size_t next = (i + 1) % 3;
		sides[i] = distanceSquared(tri->Dots[i], tri->Dots[next]);

		if (sides[i] > sides[longest])
			longest = i;
	}

	double hyp = sides[longest];
	double s1 = sides[(longest + 1) % 3];
	double s2 = sides[(longest + 2) % 3];
	// fabs는 실수 절댓값 함수. 실수 오차를 고려하여 0에 가까우면 참. 
	// 빗변의 길이를 곱해서 변의 길이가 커지더라도 오차를 적절히 고려할 수 있음.
	return fabs(hyp - s1 - s2) <= 0.000001 * hyp;
}

// 각 변의 길이 제곱을 구함
double distanceSquared(const dot2D d1, const dot2D d2)
{
	double dx = d1.x - d2.x;
	double dy = d1.y - d2.y;

	return dx * dx + dy * dy;
}
