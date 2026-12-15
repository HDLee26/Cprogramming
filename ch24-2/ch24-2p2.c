// 텍스트파일의 점수들을 가져와서 총점과 평균구해 텍스트파일로 출력
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)

#include <stdio.h>

typedef struct
{
	char name[20];
	int scores[3];
	int score_sum;
	double avg;
} Person;

int main(void)
{
	Person std;

	FILE* ifp = fopen("24-2-2data.txt", "rt");
	FILE* ofp = fopen("24-2-2res.txt", "wt");

	if (!ifp || !ofp)
	{
		puts("파일 열기 실패");
		return -1;
	}

	for (size_t i = 0; i < 3; i++)
	{
		fscanf(ifp, "%s %d %d %d", 
			std.name, &std.scores[0], &std.scores[1], &std.scores[2]);

		std.score_sum = std.scores[0] + std.scores[1] + std.scores[2];
		std.avg = std.score_sum / 3.0;

		fprintf(ofp, "%s %d %f\n", std.name, std.score_sum, std.avg);
	}

	if (!feof(ifp))
	{
		puts("값 가져오기 실패");
		return -3;
	}

	if (fclose(ifp) == EOF || fclose(ofp) == EOF)
	{
		puts("파일 닫기 오류");
		return -2;
	}
	puts("파일 생성 완료");
	return 0;
}