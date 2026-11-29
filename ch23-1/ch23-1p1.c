// 학생 1명의 학번 이름 주소를 입력 받고 출력하는 프로그램
// 구조체 변수를 함수로 넘기는 연습
// ch22-1p2.c 와 동일 문제 

#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct student
{
	int stdID;
	char name[11];
	char address[31];
} Student;

void get_data(Student* std);
void put_data(Student std);

int main(void)
{
	Student std = { 0,{ '\0' },{ '\0' } };

	// put_data(std);
	get_data(&std);
	put_data(std);

	return 0;
}

void get_data(Student* std)  // 구조체 변수의 멤버에 접근
{
	char input[41];

	fputs("학번을 입력하시오: ", stdout);
	if (fgets(input, sizeof(input), stdin) != NULL)
		input[strcspn(input, "\n")] = '\0';
	std->stdID = strtol(input, NULL, 10);

	fputs("이름을 입력하시오: ", stdout);
	if (fgets(std->name, sizeof(std->name), stdin) != NULL)
		std->name[strcspn(std->name, "\n")] = '\0';

	fputs("주소를 입력하시오: ", stdout);
	if (fgets(std->address, sizeof(std->address), stdin) != NULL)
		std->address[strcspn(std->address, "\n")] = '\0';
}

void put_data(Student std)  // 구조체 변수 복사
{
	printf("학번: %d\n", std.stdID);
	printf("이름: %s\n", std.name);
	printf("주소: %s\n", std.address);
}
