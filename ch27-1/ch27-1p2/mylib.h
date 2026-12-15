#ifndef _MYLIB_H_
#define _MYLIB_H_
#define NUM 3
typedef struct student
{
	char name[20];
	int score;
}Student;

void get_data(Student* stds, size_t n);
size_t get_first(Student* stds, size_t n);

#endif