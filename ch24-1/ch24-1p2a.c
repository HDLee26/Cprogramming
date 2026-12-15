// 텍스트 파일에서 텍스트 파일로 내용 옮기는 프로그램인데
// 마침표로 문장구분하기 a fgetc, putchar
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)
#include <stdio.h>

void transferChar(FILE* fp);

int main(void)
{
	FILE* fp = fopen("24-1-2test.txt", "rt");
	if (!fp)
	{
		puts("파일 열기 실패");
		return 1;
	}

	transferChar(fp);
	
	if (fclose(fp) == EOF)
	{
		puts("파일 닫기 실패");
		return 2;
	}

	return 0;
}

void transferChar(FILE* fp)
{
	int ch = 0;
	int after_period = 0; // flag

	while (1)
	{
		ch = fgetc(fp);
		if (ch == EOF)
			break;

		if (after_period)
		{
			// 일단 flag를 죽임
			after_period = 0;
			// 마침표 다음 문자가 스페이스이면 출력하지 않고 다음 문자로 넘어감
			if (ch == ' ')
				continue;
		}

		// 마침표가 나오면 마침표 출력하고 flag 세움
		putchar(ch);
		if (ch == '.')
		{
			putchar('\n');
			after_period = 1;
		}

	}
}
