#include <stdio.h> // printf함수선언
#include "mylib.h" // 함수선언, 구조체선언, 매크로상수NUM 정의
int main(void)
{
	Student stu[NUM];
	Student best;

	get_data(stu);
	best = get_best(stu);
	printf("최우수학생은 %s\n", best.name);
	return 0;
}