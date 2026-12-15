// 텍스트파일의 점수들을 가져와서 총점과 평균구하고 성적순으로 텍스트파일로 출력
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)

#include <stdio.h>

typedef struct
{
	char name[20];
	int score1, score2, score3;
	int score_sum;
	double avg;
} Person;

int get_data(Person* std, size_t n, FILE* fp);
void sort(Person* std, size_t n);
void put_data(Person* std, size_t n, FILE* fp);

int main(void)
{
	Person std[3];

	FILE* ifp = fopen("24-2-2data.txt", "rt");
	FILE* ofp = fopen("24-2-3res.txt", "wt");

	if (!ifp || !ofp)
	{
		puts("파일 열기 실패");
		return -1;
	}

	if (!get_data(std, sizeof(std) / sizeof(std[0]), ifp))
	{
		puts("파일에서 값 가져오는 데 실패함.");
		return -3;
	}

	for (size_t i = 0; i < 3; i++)
	{
		std[i].score_sum = std[i].score1 + std[i].score2 + std[i].score3;
		std[i].avg = std[i].score_sum / 3.0;
	}

	sort(std, sizeof(std) / sizeof(std[0]));

	put_data(std, sizeof(std) / sizeof(std[0]), ofp);
	

	if (fclose(ifp) == EOF || fclose(ofp) == EOF)
	{
		puts("파일 닫기 오류");
		return -2;
	}

	puts("파일 생성 완료");
	return 0;
}

int get_data(Person* std, size_t n, FILE* fp)
{
	for (size_t i = 0; i < n; i++)
	{
		fscanf(fp, "%s %d %d %d",
			std[i].name, &std[i].score1, &std[i].score2, &std[i].score3);
	}

	if (!feof(fp))
		return 0;
	
	return 1;
}

void sort(Person* std, size_t n)
{
	for (size_t i = 0;i < n-1; i++)
	{
		// 아직 정렬하지 않은 구간의 첫 위치를 최대로 임시 지정
		size_t maxIdx = i;

		// 정렬이 끝난 부분부터 끝까지 돌면서 최댓값의 위치 찾음
		for (size_t j = i + 1; j < n; j++)
			if (std[j].avg > std[maxIdx].avg)
				maxIdx = j;

		// 찾은 구간최대를 현재 구간의 가장 앞으로 옮김
		Person tmp = std[i];
		std[i] = std[maxIdx];
		std[maxIdx] = tmp;
	}
}

void put_data(Person* std, size_t n, FILE* fp)
{
	for (size_t i = 0; i < n; i++)
	{
		fprintf(fp, "%zu등: %s %d %f\n",
			i + 1, std[i].name, std[i].score_sum, std[i].avg);
	}
}