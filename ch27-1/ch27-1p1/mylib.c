#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

int input(void)
{
	int n;
	fputs("정수 입력: ", stdout);
	scanf("%d", &n);
	return n;
}

int bigger(int a, int b)
{
	return (a > b ? a : b);
}

void print(int n)
{
	printf("더 큰 정수: %d\n", n);
}