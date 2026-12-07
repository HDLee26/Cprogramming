// 마침표로 문장 구분하기 c strchr함수 이용
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)
#include <stdio.h>
#include <string.h>

void transferChar(char* phrase);

int main(void)
{
	char phrase[500];

	FILE* fp = fopen("24-1-2test.txt", "rt");
	if (!fp)
	{
		puts("파일 열기 실패");
		return 1;
	}

	if (!(fgets(phrase, sizeof phrase, fp)))
	{
		puts("읽기 오류");
		fclose(fp);
		return 2;
	}

	transferChar(phrase);
	
	if (fclose(fp) == EOF)
	{
		puts("파일 닫기 실패");
		return 3;
	}

	return 0;
}

void transferChar(char* phrase)
{
	char* start = phrase;  // 문단의 시작 위치
	char* period = NULL;

	// start가 가리키는 위치에서부터 마침표의 위치를 찾음. 주소 반환.
	while ((period = strchr(start, '.')) != NULL)
	{
		// 문장의 시작 위치부터 마침표까지 출력하고 다음 위치 이동
		while (start <= period)
		{
			putchar((unsigned char)*start);
			start++;
		}
		putchar('\n');

		// 마침표 다음 위치가 공백이면 그 다음 위치를 가리키게 함
		while (*start == ' ')
			start++;
	}
}