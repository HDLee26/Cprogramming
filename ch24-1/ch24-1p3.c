// 키보드로 입력한 내용을 텍스트파일에 저장하는 프로그램
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)

#include <stdio.h>

int main(void)
{
	char str[300];

	fputs("저장할 문자열을 입력하세요: ", stdout);
	if (!(fgets(str, sizeof str, stdin)))
	{
		fprintf(stderr, "입력 오류");
		return 1;
	}

	FILE* fp = fopen("24-1-3result.txt", "w");
	if (!fp)
	{
		fprintf(stderr, "파일 열기 실패");
		return 2;
	}

	for (size_t i = 0; str[i] != '\0'; i++)
	{
		if (str[i] == ' ')
		{
			fputc('\n', fp);
			continue;
		}
		fputc(str[i], fp);
	}

	if (fclose(fp) == EOF)
	{
		fprintf(stderr, "파일 닫기 실패");
		return 3;
	}

	
	return 0;
}