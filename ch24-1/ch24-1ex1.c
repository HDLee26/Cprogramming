// 파일입출력 연습
#pragma warning(disable:6031)
#include <stdio.h>

int main(void)
{
	FILE* ofp = fopen("data.txt", "wt");

	if (!(ofp))
	{
		puts("파일 열기 실패");
		return -1;
	}

	// 'A' 'B' 'C' 출력
	fputc('A', ofp); fputc('B', ofp); fputc('C', ofp); fputc('\n', ofp);

	if (fclose(ofp))
	{
		puts("파일 닫기 실패");
		return -2;
	}

	char ch;
	int i;

	FILE* ifp = fopen("data.txt", "rt");

	if (ifp == NULL)
	{
		puts("파일 열기 실패");
		return -1;
	}

	// 한 글자씩 버퍼에서 가져오고 모니터에 출력
	for (i = 0; i < 4; i++)
	{
		ch = fgetc(ifp);
		if (ch == EOF)
		{
			puts("읽기 오류 혹은 파일 끝");
			break;
		}
		fputc(ch, stdout);
	}
	
	if (fclose(ifp))
	{
		puts("파일 닫기 실패");
		return -2;
	}
	

	return 0;
}
