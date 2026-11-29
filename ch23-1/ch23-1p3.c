// 학생 3명 중 명부상 가장 먼저 나오는 학생을 구하는 프로그램
// 함수의 반환형으로 사용자 정의 자료형을 쓸 수 있다 2
// ch22-2p2.c와 동일 문제

#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)

#include <stdio.h>
#include <string.h>

typedef struct student
{
	char name[15];
	int score;
} Student;

void get_data(Student* lst, const size_t n);
void put_data(const Student* lst, const size_t n);
Student get_first(const Student* lst, const size_t n);

int main(void)
{
	Student stdList[3] = { { { '\0' }, 0 } };
	size_t n = sizeof(stdList) / sizeof(stdList[0]);
	Student firstStudent;

	// put_data(stdList, n);
	get_data(stdList, n);
	put_data(stdList, n);
	firstStudent = get_first(stdList, n);
	printf("명부에서 가장 먼저 나오는 학생 이름: %s 성적: %d \n",
		firstStudent.name, firstStudent.score);

	return 0;
}

void get_data(Student* lst, const size_t n)
{
	for (size_t i = 0; i < n; i++)
	{
		fputs("이름을 입력하시오: ", stdout);
		if (fgets(lst[i].name, sizeof(lst[i].name), stdin) != NULL)   //  (*(lst + i)).name  (lst + i)->name  
			lst[i].name[strcspn(lst[i].name, "\n")] = '\0';        

		printf("성적을 입력하시오: ");
		scanf("%d", &lst[i].score);                                   
		getchar();
	}
}

void put_data(const Student* lst, const size_t n)
{
	for (size_t i = 0; i < n; i++)
		printf("이름: %s 성적: %d \n", lst[i].name, lst[i].score);
}

Student get_first(const Student* lst, const size_t n)
{
	size_t firstIdx = 0;

	for (size_t i = 1; i < n; i++)
	{
		if (strcmp(lst[i].name, lst[firstIdx].name) < 0)
			firstIdx = i;
	}

	return lst[firstIdx];
}

// strcmp는 두 문자열을 1바이트씩 비교하는데 한글은 utf-8 기준 한 글자당 3바이트씩 해석하니까 문제가 있을 수도?
