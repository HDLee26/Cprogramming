// 텍스트 파일에서 텍스트 파일로 내용 옮기는 프로그램인데
// 마침표마다 줄바꿈해줌

#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)

#include <stdio.h>
#include <string.h>

void transferChar(FILE* des, char* str);

int main(void)
{
	char phrase[300];

	FILE* ifp = fopen("24-1-2test.txt", "r");
	if (!ifp)
	{
		fprintf(stderr, "파일 열기 실패");
		return 1;
	}

	FILE* ofp = fopen("24-1-4result.txt", "w");
	if (!ofp)
	{
		fprintf(stderr, "파일 열기 실패");
		return 1;
	}

	if (!fgets(phrase, sizeof phrase, ifp))
	{
		puts("입력 오류");
		return 2;
	}

	transferChar(ofp, phrase);
		
	if (fclose(ifp) == EOF)
	{
		fprintf(stderr, "파일 닫기 실패");
		return 3;
	}

	if (fclose(ofp) == EOF)
	{
		fprintf(stderr, "파일 닫기 실패");
		return 3;
	}

	puts("내용 복붙 완료");

	return 0;
}

void transferChar(FILE* des, char* str)
{
	char* start = str;
	char* period = NULL;

	// start가 가리키는 위치에서부터 마침표의 위치를 찾음. 주소 반환.
	while ((period = strchr(start, '.')) != NULL)
	{
		// 문장의 시작 위치부터 마침표까지 출력하고 다음 위치 이동
		while (start <= period)
		{
			fputc((unsigned char)*start, des);
			start++;
		}
		fputc('\n', des);

		// 마침표 다음 위치가 공백이면 그 다음 위치를 가리키게 함
		while (*start == ' ')
			start++;
	}
}