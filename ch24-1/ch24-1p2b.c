// 마침표로 문장구분하기 b fgets로 배열에 저장
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)
#include <stdio.h>

int main(void)
{
	char phrase[500];
	size_t i;

	FILE* fp = fopen("24-1-2test.txt", "rt");
	if (!fp)
	{
		puts("파일 열기 실패");
		return 1;
	}

	if (!(fgets(phrase, sizeof phrase, fp)))
	{
		puts("읽기 오류");
		return 2;
	}

	for (i = 0; phrase[i] != '\0'; i++)
	{
		if (phrase[i] == '.' && phrase[i+1] == ' ')
			phrase[i + 1] = '\n';
	}

	puts(phrase);


	if (fclose(fp) == EOF)
	{
		puts("파일 닫기 실패");
		return 3;
	}

	return 0;
}
