# 실습과제 1
- 구조체가 왜 필요한가?
  - 서로 관련이 있지만 자료형이 다른 변수들을 묶어서 쓰기 위함
- 공용체가 왜 필요한가?
  - 하나의 메모리 공간을 다양한 방식으로 접근하기 위함
- 열거형이 왜 필요한가?
  - 개발자가 원하는 값만을 모아 하나의 자료형으로 쓰기 위함
 
# 실습과제 2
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
typedef struct grade {
	char name[11];
	int stdID;
	int kor;
	int eng;
	int mat;
	double avg;
} StdGrade;
```
- 학생의 이름, 학번, 국어점수, 영어점수, 수학점수, 평균을 저장하는 구조체 정의
```c
void input_data(StdGrade* std);
void calAvg(StdGrade* std);
StdGrade getBestStd(StdGrade* stdList, size_t n);
```
- 구조체 변수에 값 입력 받는 함수
- 평균 구하는 함수
- 평균이 가장 높은 학생의 정보를 찾아 리턴하는 함수
```c
int main(void)
```
- main 함수 시작
```c
	StdGrade stdList[3];
	size_t  n = sizeof(stdList) / sizeof(stdList[0]);
	StdGrade bestStd;
```
- 3명의 학생의 정보를 저장하는 구조체 배열, 학생 수, 가장 평균이 높은 학생의 정보를 저장하는 구조체 변수
```c
	for (size_t i = 0; i < n; i++)
		input_data(&stdList[i]);  
```
- 3번 돌면서 학생의 정보를 입력 받음. 배열의 각 구조체변수에 접근해야하므로 &붙임.
```c
	bestStd = getBestStd(stdList, n);
```
- 평균이 가장 높은 학생의 정보를 구함. stdList 배열의 (첫번째 요소의 == 첫번째 구조체 변수) 주소를 넘김.
```c
	puts("최우수 학생 정보");
	printf("%s %d %d %d %f \n", bestStd.name, bestStd.kor, bestStd.eng, bestStd.mat, bestStd.avg);
```
- 결과 출력
```c
	return 0;
```
- 0을 반환하고 main 함수 종료
```c
void input_data(StdGrade* std)
```
- 구조체 변수에 값 입력 받는 함수. 한 구조체 변수의 주소를 인자로 받음.
```c
	char tmp[11];
```
- fgets용 문자열 임시 저장하는 배열
```c
	fputs("이름: ", stdout);
	if (fgets(tmp, sizeof(tmp), stdin) != NULL)
		tmp[strcspn(tmp, "\n")] = '\0';
	strcpy(std->name, tmp);
```
- 이름 입력 받고 줄바꿈 문자 지우고 저장. 문자열 복사에 strcpy 사용.
```c
	fputs("학번: ", stdout);
	if (fgets(tmp, sizeof(tmp), stdin) != NULL)
		std->stdID = (int)strtol(tmp, NULL, 10);
```
- 학번 입력 받고 strtol 함수로 정수로 바꿔 저장.
```c
	fputs("국어: ", stdout);
	if (fgets(tmp, sizeof(tmp), stdin) != NULL)
		std->kor = (int)strtol(tmp, NULL, 10);
```
- 국어 점수 입력 받고 strtol 함수로 정수로 바꿔 저장.
```c
	fputs("영어: ", stdout);
	if (fgets(tmp, sizeof(tmp), stdin) != NULL)
		std->eng = (int)strtol(tmp, NULL, 10);
```
- 영어 점수 입력 받고 strtol 함수로 정수로 바꿔 저장.
```c
	fputs("수학: ", stdout);
	if (fgets(tmp, sizeof(tmp), stdin) != NULL)
		std->mat = (int)strtol(tmp, NULL, 10);
```
- 수학 점수 입력 받고 strtol 함수로 정수로 바꿔 저장.
```c
	calAvg(std);
```
- 받은 정보들을 이용해 평균 구하고 그 구조체 변수에 저장. 
```c
void calAvg(StdGrade* std) {
	std->avg = (std->kor + std->eng + std->mat) / 3.0;
}
```
- 평균 구하고 바로 구조체 변수에 저장
```c
StdGrade getBestStd(StdGrade* stdArr, size_t n) {
	size_t bestIdx = 0;

	for (size_t i = 1; i < n; i++)
		if (stdArr[i].avg > stdArr[bestIdx].avg)
			bestIdx = i;
	return stdArr[bestIdx];
}
```
- 학생 명단을 인자로 받고 그 안에서 평균이 가장 높은 학생을 찾아서 구조체 변수 형태로 리턴

### 실행결과
<img width="348" height="364" alt="image" src="https://github.com/user-attachments/assets/72517bda-4289-4796-bb4e-f742e90d83bb" />

# 실습과제 3
```c
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)
```
- 문자열 관련 함수들의 보안 경고 무시용 & 리턴값 관련 경고 방지용
```c
#include <stdio.h>
```
- stdio.h 파일 포함하라
```c
union ubox {
	unsigned int rbuf;
	char mem[4];
};
```
- 4바이트 부호 없는 정수 저장할 rbuf와 1바이트씩 가리킬 mem을 가진 공용체 정의
```c
int main(void)
```
- main 함수 시작
```c
	union ubox hex;
``` 
- 공용체 변수 hex 선언
```c
	fputs("16진수 정수를 입력하시오(4바이트): ", stdout);
	scanf("%x", &hex.rbuf);
```
- 16진수 정수를 입력 받아 공용체 변수 hex의 멤버 rbuf에 저장
```c
	fputs("리틀엔디안\n", stdout);
	for (int i = 3; i >= 0; i--)
		printf("%d번째 바이트: %x \n", i+1, hex.mem[i]);
```
- 상위 바이트부터 출력. i == -1 이 되어야 하기 때문에 size_t로 선언할 수 없음. 
```c
	fputs("메모리 순서: ", stdout);
	for (size_t i = 0; i < sizeof hex.mem; i++)
		printf("%02x ", (unsigned int)hex.mem[i]);
	putchar('\n');
```
- 실제 메모리에 담긴 순서대로 출력.
```c
	return 0;
```
- 0을 반환하고 main 함수 정상 종료

### 실행결과
<img width="392" height="151" alt="image" src="https://github.com/user-attachments/assets/07db97a6-28a2-4ec9-b2d7-ad4a12323630" />

# 실습과제 4
```c
#define _CRT_SECURE_NO_WARNINGS
```
- 문자(열) 입력 함수의 보안 경고 무시용
```c
#include <stdio.h>
```
- stdio.h 파일을 포함하라
```c
typedef enum position {
	Up = 1, Down, Left, Right
} Position;
```
- 사용하고자 하는 기호 상수들을 열거형을 통해 정의
```c
void showCurrentPosition(Position current);
```
- 현재 위치를 출력하는 함수
```c
int main(void)
```
- main 함수 시작
```c
	Position direction = Up;
```
- 현재 위치 지정
```c
	while (1)
```
- 무한 루프 시작
```c
		if ((direction != Up) && (direction != Down) && (direction != Left) && (direction != Right))
			break;
```
- 알맞지 않은 입력이면 루프 종료
```c
		showCurrentPosition(direction);
```
- 현재 위치를 출력하는 함수 호출
```c
		fputs("이동방향 위(1) 아래(2) 왼쪽(3) 오른쪽(4): ", stdout);
		scanf("%d", &direction);
```
- 이동 방향을 묻고 현재 위치로 저장함
```c
	puts("종료");
```
- 루프 종료 후 안내문 출력
```c
	return 0;
```
- 0을 반환하고 main 함수 정상 종료
```c
void showCurrentPosition(Position current) {
	switch (current)
	{
	case Up:
		puts("현재방향: 위");
		break;
	case Down:
		puts("현재방향: 아래");
		break;
	case Left:
		puts("현재방향: 왼쪽");
		break;
	case Right:
		puts("현재방향: 오른쪽");
		break;
	}
{
```
- 현재 위치를 출력하는 함수. 사용자가 숫자로 받은 상수에 짝지어진 열거형 상수를 이용.
- 보기에는 문자(기호)이지만 내부적으로 상수로 처리함.

### 실행결과
<img width="374" height="170" alt="image" src="https://github.com/user-attachments/assets/3f95e67e-78f4-490f-8745-0e503276f863" />



