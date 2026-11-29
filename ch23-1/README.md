# 실습과제 1
```c
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)
```
- 문자열 관련 함수들의 보안 경고 무시용 & 리턴값 관련 경고 방지용
```c
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
```
- stdio.h, string.h, stdlib.h 파일을 포함하라
```c
typedef struct student {
	int stdID;
	char name[11];
	char address[31];
} Student;
```
- 학번, 이름, 주소 저정할 수 있는 구조체 정의하고 Student 자료형 이름 붙임
```c
void get_data(Student* std);
void put_data(Student std);
```
- 정보 입력 받는 함수, 구조체 정보를 출력하는 함수
```c
int main(void)
```
- main 함수 시작
```c
	Student std = { 0,{ '\0' },{ '\0' } };
```
- 구조체 변수 선언
```c
	get_data(&std);
	put_data(std);
```
- get_data는 멤버에 접근하기 위해 주소를 넘기고, put_data는 값만 복사해서 쓰기위해 변수명 넘김
```c
	return 0;
```
- 0을 반환하고 main 함수 정상 종료
```c
void get_data(Student* std)
	char input[41];
```
- 학번 입력 받을 임시 배열
```c
	fputs("학번을 입력하시오: ", stdout);
	if (fgets(input, sizeof(input), stdin) != NULL)
		input[strcspn(input, "\n")] = '\0';
	std->stdID = strtol(input, NULL, 10);
```
- 학번 입력 받고 input에 저장한 다음 strtol로 정수로 바꿈
```c
	fputs("이름을 입력하시오: ", stdout);
	if (fgets(std->name, sizeof(std->name), stdin) != NULL)
		std->name[strcspn(std->name, "\n")] = '\0';
```
- 이름 입력 받음. name배열이 11바이트짜리라 utf-8 기준 한글이름은 3글자까지만 받아야함.
```c
	fputs("주소를 입력하시오: ", stdout);
	if (fgets(std->address, sizeof(std->address), stdin) != NULL)
		std->address[strcspn(std->address, "\n")] = '\0';
```
- 주소 입력 받음.
```c
void put_data(Student std) {
	printf("학번: %d\n", std.stdID);
	printf("이름: %s\n", std.name);
	printf("주소: %s\n", std.address);
}
```
- 구조체 변수에 든 값들을 출력

### 실행결과
<img width="315" height="150" alt="image" src="https://github.com/user-attachments/assets/33f6a678-71f0-4dee-84a5-bf22026a202e" />


