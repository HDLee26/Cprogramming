#ifndef _MYLIB_H_ // 중복포함방지
#define _MYLIB_H_ // 중복포함방지

#define NUM 3
typedef struct student
{
	char name[20];
	int score;
} Student;

void get_data(Student* pt);
Student get_best(Student* pt);

#endif // 중복포함방지