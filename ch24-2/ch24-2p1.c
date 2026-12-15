// 3명의 정보를 입력 받고 파일에 출력하느 프로그램
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)

#include <stdio.h>

typedef struct
{
	char name[20];
	int stdId;
	double grade;
} Person;

int get_data(Person* s, size_t n);
void put_data(FILE* f, Person* s, size_t n);

int main(void)
{
	Person std[3];

	if (!get_data(std, sizeof(std) / sizeof(std[0])))
	{
		puts("입력 오류");
		return -3;
	}

	FILE* fp = fopen("24-2-1res.txt", "wt");
	if (!fp)
	{
		puts("파일 열기 오류");
		return -1;
	}

	put_data(fp, std, sizeof(std) / sizeof(std[0]));

	if (fclose(fp) == EOF)
	{
		puts("파일 닫기 실패");
		return -2;
	}

	puts("텍스트 파일 출력 완료");
	return 0;
}

int get_data(Person* s, size_t n)
{
	int return_error;

	for (size_t i = 0; i < n; i++)
	{
		fputs("이름, 학번, 학점 입력: ", stdout);
		return_error = scanf("%s %d %lf", s[i].name, &s[i].stdId, &s[i].grade);
		// %s는 앞에 있는 공백문자는 무시하니까 getchar(); 필요없음.
		if (return_error != 3)
			return 0;
		// 입력 받은 인자가 3개인지만 체크함. 이외 입력오류는 체크 못함.
	}
	return 1;
}

void put_data(FILE* f, Person* s, size_t n)
{
	for (size_t i = 0; i < n; i++)
	{
		fprintf(f, "%s %d %g\n", s[i].name, s[i].stdId, s[i].grade);
	}
}
