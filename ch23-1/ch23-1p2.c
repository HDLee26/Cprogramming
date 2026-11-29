// 학생 3명 중 최고 성적인 학생을 구하는 프로그램
// 함수의 리턴형으로 사용자 정의 자료형을 쓸 수 있다. 1
// ch22-2p1.c와 동일 문제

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
Student get_best(const Student* lst, const size_t n);

int main(void)
{
	Student stdList[3] = { { { '\0' }, 0 } };
	size_t n = sizeof(stdList) / sizeof(stdList[0]);
	Student bestStudent;

	// put_data(stdList, n);
	get_data(stdList, n);
	put_data(stdList, n);
	bestStudent = get_best(stdList, n);
	printf("최우수학생 이름: %s 성적: %d \n",
		bestStudent.name, bestStudent.score);

	return 0;
}

void get_data(Student* lst, const size_t n)
{
	for (size_t i = 0; i < n; i++)
	{
		fputs("이름을 입력하시오: ", stdout);
		if (fgets(lst[i].name, sizeof(lst[i].name), stdin) != NULL)   //  (*(lst + i)).name  (lst + i)->name  
			lst[i].name[strcspn(lst[i].name, "\n")] = '\0';           //  name 자체도 배열이라 & 필요없음.
		
		printf("성적을 입력하시오: ");
		scanf("%d", &lst[i].score);                                   //  score는 변수라서 & 필요함.
		getchar();
	}
}

void put_data(const Student* lst, const size_t n) 
{
	for (size_t i = 0; i < n; i++)
		printf("이름: %s 성적: %d \n", lst[i].name, lst[i].score);
}

Student get_best(const Student* lst, const size_t n)
{
	size_t topIdx = 0;

	for (size_t i = 1; i < n; i++)
	{
		if (lst[i].score > lst[topIdx].score)
			topIdx = i;
	}

	return lst[topIdx];
}

// 배열 인덱스 lst[i].name 
// 구조체 포인터 (lst + i)->name
// (lst + i) i번째 구조체 주소 || (*(lst + i)) i번째 구조체 자체 == lst[i]
