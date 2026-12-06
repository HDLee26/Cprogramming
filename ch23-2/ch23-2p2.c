// 3명의 정보를 입력 받아 평균점수를 계산하고, 평균점수가 가장 높은 사람의 정보를 출력하는 프로그램
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct grade
{
	char name[11];
	int stdID;
	int kor;
	int eng;
	int mat;
	double avg;
} StdGrade;

void input_data(StdGrade* std);
void calAvg(StdGrade* std);
StdGrade getBestStd(StdGrade* stdList, size_t n);

int main(void)
{
	StdGrade stdList[3];
	size_t  n = sizeof(stdList) / sizeof(stdList[0]);
	StdGrade bestStd;

	for (size_t i = 0; i < n; i++)
		input_data(&stdList[i]);
	bestStd = getBestStd(stdList, n);
	puts("최우수 학생 정보");
	printf("%s %d %d %d %f \n", bestStd.name, bestStd.kor, bestStd.eng, bestStd.mat, bestStd.avg);
	return 0;
}

void input_data(StdGrade* std)
{
	char tmp[11];

	fputs("이름: ", stdout);
	if (fgets(tmp, sizeof(tmp), stdin) != NULL)
		tmp[strcspn(tmp, "\n")] = '\0';
	strcpy(std->name, tmp);

	fputs("학번: ", stdout);
	if (fgets(tmp, sizeof(tmp), stdin) != NULL)
		std->stdID = (int)strtol(tmp, NULL, 10);

	fputs("국어: ", stdout);
	if (fgets(tmp, sizeof(tmp), stdin) != NULL)
		std->kor = (int)strtol(tmp, NULL, 10);

	fputs("영어: ", stdout);
	if (fgets(tmp, sizeof(tmp), stdin) != NULL)
		std->eng = (int)strtol(tmp, NULL, 10);

	fputs("수학: ", stdout);
	if (fgets(tmp, sizeof(tmp), stdin) != NULL)
		std->mat = (int)strtol(tmp, NULL, 10);

	calAvg(std);
}

void calAvg(StdGrade* std)
{
	std->avg = (std->kor + std->eng + std->mat) / 3.0;
}

StdGrade getBestStd(StdGrade* stdArr, size_t n)
{
	size_t bestIdx = 0;

	for (size_t i = 1; i < n; i++)
	{
		if (stdArr[i].avg > stdArr[bestIdx].avg)
			bestIdx = i;
	}
	return stdArr[bestIdx];
}
