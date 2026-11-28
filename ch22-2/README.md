# 실습과제 1
```c
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)
```
- 문자 문자열 관련 함수들 보안 경고 무시용 & 반환값 관련 경고 무시용
```c
#include <stdio.h>
#include <string.h>
```
- stdio.h, string.h 파일을 포함하라
```c
typedef struct student {
	char name[11];
	int score;
} STD;
```
- 학생 이름과 성적을 저장할 구조체 정의
- 참고로 utf-8 기준 한글 한 자당 3바이트 차지하므로 입력받을 때 세글자 + \n + \0 11바이트 다 참.
```c
void inputScore(STD* lst, size_t n);
size_t getTopStd(const STD* lst, size_t n);
```
- 성적 입력하는 함수, 최고점수 학생을 구하는 함수
```c
int main(void)
```
- main 함수 시작
```c
	STD stdList[3] = { { { '\0' }, 0 } };
```
- 각 배열의 멤버 변수들을 초기화 -> 구조체{ 배열{ name 배열{ }, score 변수} }
```c
	size_t n = sizeof(stdList) / sizeof(stdList[0]);
```
- 구조체 배열의 원소 개수
```c
	size_t topIndex;
```
- 최고점수 학생의 인덱스
```c
	inputScore(stdList, n);
	topIndex = getTopStd(stdList, n);
```
- 함수 호출
```c
	printf("최우수 학생의 이름은 %s, 점수는 %d점\n", stdList[topIndex].name, stdList[topIndex].score);
```
- 결과 출력
```c
	return 0;
```
- 0을 반환하고 main 함수 정상 종료
```c
void inputScore(STD* lst, size_t n)
	for (size_t i = 0; i < n; i++)
```
- 각 배열에 접근하면서
```c
		fputs("이름을 입력하시오: ", stdout);
		if (fgets(lst[i].name, sizeof(lst[i].name), stdin) != NULL)
			lst[i].name[strcspn(lst[i].name, "\n")] = '\0';
```
- 이름 입력 받고 (name이 배열이라 & 쓰지 않음)
```c
		printf("성적을 입력하시오: ");
		scanf("%d", &lst[i].score);
		getchar();
```
- 성적 입력 받음. (score는 변수이므로 & 필요함)
- getchar();는 버퍼에 남은 '\n' 지우는 용도
```c
size_t getTopStd(const STD* lst, size_t n)
	size_t top = 0;
```
- 0번 학생을 최고득점 학생으로 임시 저장
```c
	for (size_t i = 1; i < n; i++)
		if (lst[i].score > lst[top].score)
			top = i;
```
- 각 배열에 담긴 score에 접근하여 최고득점인 학생의 인덱스를 구해서
```c
	return top;
```
- 그 인덱스를 반환함.
- 구조체 (변수) 배열의 멤버에 접근할 때는 3가지 방법을 쓸 수 있음.
  - 인덱스 lst[i].name
  - 구조체 포인터 (lst + i)->name
  - 역참조 (*(lst + i)).name

### 실행결과
<img width="406" height="172" alt="image" src="https://github.com/user-attachments/assets/aceea9e3-8a99-42bb-9077-4e4eb9293649" />

# 실습과제 2, 3
```c
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)
```
- 문자 문자열 관련 함수들 보안 경고 무시용 & 반환값 관련 경고 무시용
```c
#include <stdio.h>
#include <string.h>
```
- stdio.h, string.h 파일을 포함하라
```c
typedef struct student {
	char name[11];
	int score;
} STD;
```
- 학생 이름과 성적을 저장할 구조체 정의
```c
void inputScore(STD* lst, size_t n);
size_t getFirstStd(STD* lst, size_t n);
```
- 성적 입력하는 함수, 명부상 가장 앞에 나오는 학생의 인덱스 구하는 함수
```c
int main(void)
```
- main 함수 시작
```c
	STD stdList[3] = { { { '\0' }, 0 } };
	size_t n = sizeof(stdList) / sizeof(stdList[0]);
	size_t first;
```
- 구조체 배열, 배열의 원소의 개수, 명부상 가장 앞에 나오는 학생의 인덱스 
```c
	inputScore(stdList, n);
	first = getFirstStd(stdList, n);
```
- 함수 호출
```c
	printf("출석부에서 가장 먼저 나오는 학생: %s의 성적: %d \n", stdList[first].name, stdList[first].score);
```
- 결과 출력
```c
	return 0;
```
- 0을 반환하고 main 함수 정상 종료
```c
void inputScore(STD* lst, size_t n) {
	for (size_t i = 0; i < n; i++) {
		fputs("이름을 입력하시오: ", stdout);
		if (fgets((lst + i)->name, sizeof(lst[i].name), stdin) != NULL) 
			(*(lst + i)).name[strcspn(lst[i].name, "\n")] = '\0';
		printf("성적을 입력하시오: ");
		scanf("%d", &(lst + i)->score);      // &lst[i].score  &(*(lst + i)).score
		getchar();
	}
}
```
- 각 배열에 접근하면서 이름과 성적 입력 받음
```c
size_t getFirstStd(STD* lst, size_t n)
	size_t firstStdIndex = 0;
```
- 0번째 학생을 가장 앞에 나오는 학생으로 임시 설정
```c
	for (size_t i = 1; i < n; i++)
		(strcmp((lst + i)->name, lst[firstStdIndex].name) < 0)   
			firstStdIndex = i;
```
- 나머지 두 배열에 담긴 name에 접근하여 가장 앞에 나오는 학생의 인덱스를 찾고
```c
	return firstStdIndex;
```
- 그 인덱스를 반환함.

### 실행결과
<img width="439" height="174" alt="image" src="https://github.com/user-attachments/assets/77ccf513-5744-4364-bd9c-6636f3920b32" />

- (lst + i) i번째 구조체 주소 || (*(lst + i)) i번째 구조체 자체
- 구조체 포인터 (lst + i)->score  || 인덱스 연산 lst[i].score  || 역참조 (*(lst + i)).score
- 주소 구하려면 &만 붙이면 되고.

# 실습과제 4
```c
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)
```
- 문자 문자열 관련 함수들 보안 경고 무시용 & 반환값 관련 경고 무시용
```c
#include <stdio.h>
```
- stdio.h 파일을 포함하라
```c
typedef struct dot2D {
	double x, y;
} dot2D;
```
- 2차원 평면 상의 점을 표현할 구조체
```c
typedef struct triangle {
	dot2D Dots[3];
} Triangle;
```
- 좌표 3개로 표현할 삼각형 구조체
```c
void inputDots(Triangle* tri, size_t n);
void showDots(const Triangle* tri, size_t n);
int isRAT(const Triangle* tri);  // Right-Angle Triangle
double distanceSquared(const dot2D d1, const dot2D d2);
```
- 좌표 입력 받는 함수
- 좌표 출력하는 함수
- 직각삼각형 판단하는 함수
- 각 변의 길이 제곱을 구하는 함수
```c
int main(void)
```
- main 함수 시작
```c
	Triangle tri = { { 0, 0 } };
```
- 삼각형 변수 초기화
```c
	inputDots(&tri, 3);
	showDots(&tri, 3);
```
- 함수 호출
```c
	if (isRAT(&tri))
		puts("직각삼각형O");
	else
		puts("직각삼각형X");
```
- 직각삼각형 판단
```c
	return 0;
```
- 0을 반환하고 main 함수 정상 종료
```c
void inputDots(Triangle* tri, size_t n) {
	for (size_t i = 0; i < n; i++) {
		printf("%zu번째 점 입력 (예시: 4, 5): ", i + 1);
		scanf("%lf, %lf", &tri->Dots[i].x, &tri->Dots[i].y);
	}
}
```
- 좌표 배열 이동하면서 x, y좌표 각각 입력 받아 저장
```c
void showDots(const Triangle* tri, size_t n)
	for (size_t i = 0; i < n; i++)
		printf("%zu번째 점(x, y) : (%.2f, %.2f) \n", i + 1, tri->Dots[i].x, tri->Dots[i].y);
```
- 좌표 배열 이동하면서 x, y좌표 각각 출력
```c
int isRAT(const Triangle* tri)
	double AB, BC, CA;
```
- 각 변의 길이의 제곱을 저정할 변수들
```c
	AB = distanceSquared(tri->Dots[0], tri->Dots[1]);
	BC = distanceSquared(tri->Dots[1], tri->Dots[2]);
	CA = distanceSquared(tri->Dots[2], tri->Dots[0]);
```
- 점 사이의 거리를 구하는 함수에 좌표 2개씩 던져주고 변의 길이 제곱을 구함
```c
	return ((AB + BC == CA) || (BC + CA == AB) || (CA + AB == BC));
```
- 피타고라스 법칙을 만족하는지 판단
```c
double distanceSquared(const dot2D d1, const dot2D d2)
	double dx = d1.x - d2.x;
	double dy = d1.y - d2.y;
```
- 받은 두 점에서 x좌표 차이, y좌표 차이 구하고
```c
	return dx * dx + dy * dy;
```
- 제곱의 합을 구해서 리턴함

### 실행결과
<img width="303" height="182" alt="image" src="https://github.com/user-attachments/assets/748710f9-3478-48bb-90d1-033393fae032" />
<img width="292" height="171" alt="image" src="https://github.com/user-attachments/assets/a5600cbf-e7e7-4aca-a83a-af205d07fdbb" />






