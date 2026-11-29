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

# 실습과제 2
```c
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)
```
- 문자열 관련 함수들의 보안 경고 무시용 & 리턴값 관련 경고 방지용
```c
#include <stdio.h>
#include <string.h>
```
- stdio.h, string.h 파일을 포함하라
```c
typedef struct student {
	char name[15];
	int score;
} Student;
```
- 이름 성적 저장할 구조체 정의하고 Student 자료형 이름 붙임
```c
void get_data(Student* lst, const size_t n);
void put_data(const Student* lst, const size_t n);
Student get_best(const Student* lst, const size_t n);
```
- 정보 입력 받는 함수, 구조체 변수 정보 출력하는 함수, 성적이 가장 좋은 학생을 찾는 함수
```c
int main(void)
```
- main 함수 시작
```c
	Student stdList[3] = { { { '\0' }, 0 } };
	size_t n = sizeof(stdList) / sizeof(stdList[0]);
	Student bestStudent;
```
- 학생 3명분의 이름과 성적을 저장하기 위해 배열로 선언
- 학생 수
- 가장 성적이 좋은 학생의 이름과 성적을 저장할 구조체 변수
```c
	get_data(stdList, n);
	put_data(stdList, n);
	bestStudent = get_best(stdList, n);
```
- 함수 호출
```c
	printf("최우수학생 이름: %s 성적: %d \n", bestStudent.name, bestStudent.score);
```
- 결과 출력
```c
	return 0;
```
- 0을 반환하고 main 함수 정상 종료
```c
void get_data(Student* lst, const size_t n)
	for (size_t i = 0; i < n; i++)
		fputs("이름을 입력하시오: ", stdout);
		if (fgets(lst[i].name, sizeof(lst[i].name), stdin) != NULL)
			lst[i].name[strcspn(lst[i].name, "\n")] = '\0';
```
- 이름 입력 받음. name 자체도 배열이라 & 필요없음.
```c
		printf("성적을 입력하시오: ");
		scanf("%d", &lst[i].score);
		getchar();
```
- 성적 입력 받음. score는 일반변수라 & 필요함. getchar() 버퍼에 남은 '\n' 읽어서 지우는 용도.
```c
void put_data(const Student* lst, const size_t n) {
	for (size_t i = 0; i < n; i++)
		printf("이름: %s 성적: %d \n", lst[i].name, lst[i].score);
}
```
- 구조체 배열 돌면서 각 학생의 이름과 성적을 출력하는 함수
```c
Student get_best(const Student* lst, const size_t n)
	size_t topIdx = 0;
```
- 성적이 가장 좋은 학생을 0번 학생으로 임시 설정
```c
	for (size_t i = 1; i < n; i++)
		if (lst[i].score > lst[topIdx].score)
			topIdx = i;
```
- 성적만 비교해서 가장 성적이 좋은 학생의 인덱스를 찾음
```c
	return lst[topIdx];
```
- 성적이 가장 좋은 학생의 정보를 리턴.

### 실행결과
<img width="310" height="231" alt="image" src="https://github.com/user-attachments/assets/e75c013a-9a72-416b-bfc5-6fcd4c7d2fda" />

- 복습
  - 배열 ```arr[i] == *(arr + i)``` 값 |  ```&arr[i] == (arr + i)``` 주소
  - 구조체 (배열) ```(lst + i)``` i번째 구조체 변수 주소 | ```(*(lst + i)) == lst[i]``` i번째 구조체 변수 자체
  - 멤버 접근 ```(lst + i)->name == (*(lst + i)).name == lst[i].name```
 
# 실습과제 3
```c
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)
```
- 문자열 관련 함수들의 보안 경고 무시용 & 리턴값 관련 경고 방지용
```c
#include <stdio.h>
#include <string.h>
```
- stdio.h, string.h 파일을 포함하라
```c
typedef struct student {
	char name[15];
	int score;
} Student;
```
- 이름 성적 저장할 구조체 정의하고 Student 자료형 이름 붙임
```c
void get_data(Student* lst, const size_t n);
void put_data(const Student* lst, const size_t n);
Student get_first(const Student* lst, const size_t n);
```
- 정보 입력 받는 함수, 구조체 변수 정보 출력하는 함수, 명부상 가장 앞에 나오는 학생을 찾는 함수
```c
int main(void)
```
- main 함수 시작
```c
	Student stdList[3] = { { { '\0' }, 0 } };
	size_t n = sizeof(stdList) / sizeof(stdList[0]);
	Student firstStudent;
```
- 학생 3명분의 이름과 성적을 저장하기 위해 배열로 선언
- 학생 수
- 명부상 가장 앞에 나오는 학생의 이름과 성적을 저장할 구조체 변수
```c
	get_data(stdList, n);
	put_data(stdList, n);
	firstStudent = get_first(stdList, n);
```
- 함수 호출
```c
	printf("명부에서 가장 먼저 나오는 학생 이름: %s 성적: %d \n", firstStudent.name, firstStudent.score);
```
- 결과 출력
```c
	return 0;
```
- 0을 반환하고 main 함수 정상 종료
```c
void get_data(Student* lst, const size_t n) {
	for (size_t i = 0; i < n; i++) {
		fputs("이름을 입력하시오: ", stdout);
		if (fgets(lst[i].name, sizeof(lst[i].name), stdin) != NULL)
			lst[i].name[strcspn(lst[i].name, "\n")] = '\0';

		printf("성적을 입력하시오: ");
		scanf("%d", &lst[i].score);
		getchar();
	}
}
```
- 학생 3명의 이름과 성적을 입력 받는 함수
```c
void put_data(const Student* lst, const size_t n) {
	for (size_t i = 0; i < n; i++)
		printf("이름: %s 성적: %d \n", lst[i].name, lst[i].score);
}
```
- 학생 3명의 이름과 성적을 출력하는 함수
```c
Student get_first(const Student* lst, const size_t n)
	size_t firstIdx = 0;
```
- 0번째 학생을 가장 먼저 나오는 학생으로 임시 설정
```c
	for (size_t i = 1; i < n; i++)
		if (strcmp(lst[i].name, lst[firstIdx].name) < 0)
```
- 나머지 두 명의 이름을 비교해서
```c
			firstIdx = i;
```
- 앞에 나오는 이름으로 firstIdx 갱신
```c
	return lst[firstIdx];
```
- 가장 앞에 나오는 학생의 정보를 리턴함.
- strcmp는 두 문자열을 1바이트씩 비교하는데 한글은 utf-8 기준 한 글자당 3바이트씩 해석하니까 문제가 있을 수도?

### 실행결과
<img width="432" height="230" alt="image" src="https://github.com/user-attachments/assets/ade26bcc-0816-450a-a339-3f36c7188890" />

# 실습과제 4
```c
#include <stdio.h>
```
- stdio.h 파일을 포함하라
```c
typedef struct point {
	int x;
	int y;
} Point;
```
- 2차원 평면의 점을 저장할 구조체 정의하고 Point로 이름 붙임
```c
void swap_struct(Point* po1, Point* po2) {
	Point tmp = *po1;
	*po1 = *po2;
	*po2 = tmp;
}
```
- 구조체 변수끼리 스왑하는 함수.
- 구조체 변수끼리 대입 연산이 가능하고 각 멤버의 값이 복사됨.
```c
int main(void)
```
- main 함수 시작
```c
	Point pos1 = { 1, 2 };
	Point pos2 = { -1, -2 };
```
- 구조체 변수 생성
```c
	puts("교환 전");
	printf("pos1 (%d, %d) | pos2 (%d, %d) \n", pos1.x, pos1.y, pos2.x, pos2.y);
```
- 교환 전 두 변수가 가진 좌표
```c
	swap_struct(&pos1, &pos2);
```
- 스왑 함수 호출하고 변수의 주소를 인자로 넘김
```c
	puts("교환 후");
	printf("pos1 (%d, %d) | pos2 (%d, %d) \n", pos1.x, pos1.y, pos2.x, pos2.y);
```
- 교환 후 두 변수가 가진 좌표
```c
	return 0;
```
- 0을 반환하고 main 함수 정상 종료

### 실행결과 
<img width="292" height="130" alt="image" src="https://github.com/user-attachments/assets/82149806-fe4a-4d9f-90e6-6114b135976f" />







