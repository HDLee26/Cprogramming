// 텍스트 파일에서 텍스트 파일로 내용 옮기는 프로그램인데
// 마침표마다 줄바꿈해줌

#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)

#include <stdio.h>
#include <string.h>

void transferChar(FILE* des, FILE* src);

int main(void)
{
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

	transferChar(ofp, ifp);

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

void transferChar(FILE* des, FILE* src)
{
	int ch = 0;
	int after_period = 0; // flag

	while (1)
	{
		ch = fgetc(src);
		if (ch == EOF)
			break;

		if (after_period)
		{
			// 일단 flag를 죽임
			after_period = 0;
			// 마침표 다음 문자가 공백 문자는 출력하지 않고 다음 문자로 넘어감
			if (ch == ' ')
				continue;
		}

		fputc(ch, des);
		if (ch == '.')
		{
			fputc('\n', des);
			after_period = 1;
		}

	}
}