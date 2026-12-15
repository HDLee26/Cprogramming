#define _CRT_SECURE_NO_WARNINGS // scanf함수오류방지
#include <stdio.h> // printf, scanf함수선언
#include "mylib.h" // 구조체선언, 매크로상수NUM 정의

void get_data(Student* pt)
{
	for (size_t i = 0; i < NUM; i++)
	{
		printf("이름: "); scanf("%s", pt[i].name);
		printf("성적: "); scanf("%d", &pt[i].score);
	}
}
Student get_best(Student* pt)
{
	Student best = pt[0];
	for (size_t i = 1; i < NUM; i++)
		if (pt[i].score > best.score)
			best = pt[i];
	return best;
}