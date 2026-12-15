#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>

int input(void)
{
	int n;
	fputs("정수 하나 입력: ", stdout);
	scanf("%d", &n);
	return n;
}

double fx(int x)
{
	return 1.5 * pow((double)x, 3.0) - 3 * x + 0.7;
}

void print(double n)
{
	printf("함수값: %f\n", n);
}
