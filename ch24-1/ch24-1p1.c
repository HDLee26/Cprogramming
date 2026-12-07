// a.txt에 있는 문자들을 하나씩 b.txt로 옮기는 프로그램
// transferChar의 오류 코드 추가해야 함. 오류랑 EOF 구분할 수 있게.
// 파일열고 닫는 건 굳이 함수 따로 만들 필요있나 싶긴함.
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)
#include <stdio.h>
#include <string.h>
#include <limits.h>

int inputFileName(char* FileName, size_t size);
FILE* OpenFile(char* FileName, char* mode);
int CloseFile(FILE* Stream);
void transferChar(FILE* inp, FILE* out);

int main(void)
{
	char copFileName[20];
	char outFileName[20];
	FILE* ifp = NULL;
	FILE* ofp = NULL;

	fputs("복사할 파일명: ", stdout);
	if (!(inputFileName(copFileName, sizeof(copFileName))))
	{
		puts("입력 오류");
		return 1;
	}

	fputs("복사받을 파일명: ", stdout);
	if (!(inputFileName(outFileName, sizeof(outFileName))))
	{
		puts("입력 오류");
		return 1;
	}

	// 디렉토리에 a.txt를 미리 만들어둬야 함.
	if (!(ifp = OpenFile(copFileName, "rt")))
	{
		puts("파일 열기 실패");
		return 2;
	}
	
	if (!(ofp = OpenFile(outFileName, "rt")))
	{
		puts("파일 열기 실패");
		return 2;
	}

	transferChar(ifp, ofp);

	if (!(CloseFile(ifp)))
	{
		puts("파일 닫기 실패");
		return 3;
	}

	if (!(CloseFile(ofp)))
	{
		puts("파일 닫기 실패");
		return 3;
	}

	puts("a.txt파일을 b.txt파일로 복사했습니다.");
	return 0;
}

int inputFileName(char* FileName, size_t size)
{
	if (size < 2 || size > INT_MAX)
		return 0;

	if (!(fgets(FileName, (int)size, stdin)))
		return 0;

	FileName[strcspn(FileName, "\n")] = '\0';
	return 1;
}

FILE* OpenFile(char* FileName, char* mode)
{
	FILE* fp = fopen(FileName, mode);
	return fp;
}

int CloseFile(FILE* Stream)
{
	if (fclose(Stream) == EOF)
		return 0;
	return 1;
}

void transferChar(FILE* inp, FILE* out)
{
	char ch;
	while (1)
	{
		ch = fgetc(inp);
		if (ch == EOF)
		{
			puts("읽기 오류 혹은 파일 끝");
			break;
		}
		fputc(ch, out);
	}
}
