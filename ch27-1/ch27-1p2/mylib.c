#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include "mylib.h" // 구조체 정의
void get_data(Student* stds, size_t n)
{
	for (int i = 0; i < n; i++) 
	{
		fputs("이름을 입력하시오: ", stdout);
		scanf("%s", stds[i].name);
		fputs("성적을 입력하시오: ", stdout);
		scanf("%d", &stds[i].score);
	}
	
}
size_t get_first(Student* stds, size_t n)
{
	size_t firstIdx = 0;
	for (size_t i = 1; i < n; i++)
	{
		if (strcmp(stds[i].name, stds[firstIdx].name) < 0)
			firstIdx = i;
	}
	return firstIdx;
}