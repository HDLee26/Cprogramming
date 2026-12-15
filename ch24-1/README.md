# 실습과제 1
```c
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)
```
- 문자(열) 입력 함수 경고 방지용 & 리턴값 관련 경고 방지용
```c
#include <stdio.h>
#include <string.h>
#include <limits.h>
```
- stdio.h string.h limits.h 파일을 포함하라.
- limits.h 는 INT_MAX를 쓰기 위해 넣음.
```c
int inputFileName(char* FileName, size_t size);
FILE* OpenFile(char* FileName, char* mode);
int CloseFile(FILE* Stream);
void transferChar(FILE* inp, FILE* out);
```
- 텍스트파일명을 입력 받는 함수
- 스트림 생성하는 함수
- 스트림 해제하는 함수
- 문자를 하나씩 옮기는 함수
```c
int main(void)
```
- main 함수 시작
```c
	char copFileName[20];
	char outFileName[20];
```
- 복사할 문자열이 담긴 텍스트파일명을 저장할 배열 선
- 문자열을 붙여넣을 곳의 텍스트파일명을 저장할 배열 선언
```c
	FILE* ifp = NULL;
	FILE* ofp = NULL;
```
- 읽기모드로 열 파일의 주소를 저장할 구조체 포인터 선언
- 쓰기모드로 열 파일의 주소를 저장할 구조체 포인터 선언
```c
	fputs("복사할 파일명: ", stdout);
	if (!(inputFileName(copFileName, sizeof(copFileName)))) {
		puts("입력 오류");
		return 1;
  }
```
- 문자열을 복사할 파일명을 copFileName에 저장
```c
	fputs("복사받을 파일명: ", stdout);
	if (!(inputFileName(outFileName, sizeof(outFileName)))) {
		puts("입력 오류");
		return 1;
  }
```
- 문자열을 복사받을 파일명을 outFileName에 저장
```c
	if (!(ifp = OpenFile(copFileName, "rt"))) {
		puts("파일 열기 실패");
		return 2;
  }
```
- copFileName에 담긴 텍스트파일명을 찾아 스트림을 생성하고 주소를 넘김
```c
	if (!(ofp = OpenFile(outFileName, "rt"))) {
		puts("파일 열기 실패");
		return 2;
  }
```
- outFileName에 담긴 텍스트파일명을 찾아 스트림을 생성하고 주소를 넘김
```c
	transferChar(ifp, ofp);
```
- copFileName에서 outFileName으로 문자를 하나씩 옮기는 함수 
```c
	if (!(CloseFile(ifp))) {
		puts("파일 닫기 실패");
		return 3;
  }
```
- ifp에 담긴 스트림을 해제
```c
	if (!(CloseFile(ofp))) {
		puts("파일 닫기 실패");
		return 3;
  }
```
- ofp에 담긴 스트림을 해제
```c
	puts("a.txt파일을 b.txt파일로 복사했습니다.");
```
- 안내문
```c
	return 0;
```
- 0을 반환하고 main 함수 정상 종료
```c
int inputFileName(char* FileName, size_t size)
```
- 텍스트파일명을 입력 받아 저장하는 함수
```c
	if (size < 2 || size > INT_MAX)
		return 0;
```
- size_t형 변수를 int형으로 변환하기 전에 범위 체크
```c
	if (!(fgets(FileName, (int)size, stdin)))
		return 0;
```
- 읽기 오류거나 EOF이면 0을 반환
```c
	FileName[strcspn(FileName, "\n")] = '\0';
```
- 입력 받은 문자열에 '\n'을 '\0'으로 바꿔 저장
```c
	return 1;
```
- 정상적으로 작동하면 1을 반환
```c
FILE* OpenFile(char* FileName, char* mode) {
	FILE* fp = fopen(FileName, mode);
	return fp;
}
```
- 스트림을 생성하는 함수
- 스트림을 생성하고 주소 반환 (정상 주소 or NULL)
```c
int CloseFile(FILE* Stream) {
	if (fclose(Stream) == EOF)
		return 0;
	return 1;
}
```
- 스트림을 해제하는 함수
```c
void transferChar(FILE* inp, FILE* out)
```
- 문자 하나씩 옮기는 함수
```c
	char ch;
```
- 각 문자 한번 저장할 변수
```c
	while (1) {
```
- 무한루프 시작
```c
		ch = fgetc(inp);
		if (ch == EOF) {
			puts("읽기 오류 혹은 파일 끝");
			break;
    }
```
- inp 파일에서 문자 하나 읽어서
```c
		fputc(ch, out);
  }
```
-  out파일에 하나씩 붙여넣음
-  transfer함수에 오류랑 EOF 구분하도록 코드 추가해야 함.

### 실행결과
<img width="333" height="120" alt="image" src="https://github.com/user-attachments/assets/714e9893-0374-40f2-8a90-c12c189e4b13" />

# 실습과제 2-a
```c
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)
```
- 문자(열) 입력 함수 경고 방지용 & 리턴값 관련 경고 방지용
```c
#include <stdio.h>
```
- stdio.h 헤더 파일을 포함하라
```c
void transferChar(FILE* fp);
```
- 문자를 하나씩 옮겨서 출력하는 함수 
```c
int main(void)
```
- main 함수 시작
```c
	FILE* fp = fopen("24-1-2test.txt", "rt");
	if (!fp) {
		puts("파일 열기 실패");
		return 1;
	}
```
- 미리 작성해둔 텍스트파일에 대한 스트림 생성
```c
	transferChar(fp);
```
- 텍스트 파일에서 문자를 하나씩 읽고 모니터에 출력하는 함수
```c
	if (fclose(fp) == EOF) {
		puts("파일 닫기 실패");
		return 2;
	}
```
- 스트림 해제
```c
	return 0;
```
- 0을 반환하고 main 함수 정상 종료
```c
void transferChar(FILE* fp)
	int ch = 0;
	int after_period = 0;
```
- 문자 하나 저장해둘 변수. EOF 저장을 위해 int형으로 선언.
- 마침표가 나왔는지 안나왔는지 체크할 플래그 변수
```c
	while (1)
```
- 무한 루프 시작
```c
		ch = fgetc(fp);
```
- 문자 하나 가져와서
```c
		if (ch == EOF)
			break;
```
- 파일 끝이면 루프 탈출
```c
		if (after_period)
			after_period = 0;
```
- 일단 플래그를 죽임
```c
			if (ch == ' ')
				continue;
```
- 마침표 다음 문자가 공백 문자이면 출력하지 않고 다음 문자로 넘어감
```c
		putchar(ch);
```
- 정상적이면 문자 계속 출력
```c
		if (ch == '.') {
			putchar('\n');
			after_period = 1;
		}
```
-  마침표 출력하고 '\n' 추가로 출력한 후 플래그를 살림

# 실습과제 2-b
```c
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)
```
- 문자(열) 입력 함수 경고 방지용 & 리턴값 관련 경고 방지용
```c
#include <stdio.h>
```
- stdio.h 헤더 파일을 포함하라
```c
int main(void)
```
- main 함수 시작
```c
	char phrase[500];
```
- 텍스트파일의 문장들을 통째로 저장할 배열
```c
	FILE* fp = fopen("24-1-2test.txt", "rt");
	if (!fp) {
		puts("파일 열기 실패");
		return 1;
	]
```
- 미리 작성해둔 텍스트파일을 읽기 모드로 스트림 생성
```c
	if (!(fgets(phrase, sizeof phrase, fp))) {
		puts("읽기 오류");
		return 2;
	}
```
- 텍스트파일의 내용들을 통째로 배열에 저장
```c
	for (size_t i = 0; phrase[i] != '\0'; i++) {
		if (phrase[i] == '.' && phrase[i+1] == ' ')
			phrase[i + 1] = '\n';
	}
```
- '.' '&nbsp;' 연달아 나오면 '&nbsp;' 자리에 '\n'대신 저장함
- 저장된 문자열의 마지막 부분에 도달해도 그자리는 어차피 fgets 탓에 '\0'이라 문제없음.
```c
	puts(phrase);
```
- 수정한 결과물을 출력
```c
	if (fclose(fp) == EOF) {
		puts("파일 닫기 실패");
		return 3;
	}
```
- 연결해둔 스트림 해제
```c
	return 0;
```
- 0을 반환하고 main함수 정상 종료

### 실행결과
<img width="271" height="136" alt="image" src="https://github.com/user-attachments/assets/bec6f949-34ff-4181-8f21-1444d9146ad7" />

# 실습과제 3
```c
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)
```
- 문자(열) 입력 함수 경고 방지용 & 리턴값 관련 경고 방지용
```c
#include <stdio.h>
```
- stdio.h 헤더 파일을 포함하라
```c
int main(void)
```
- main 함수 시작
```c
	char str[300];
```
- 문자열 입력 받아 저장할 배열
```c
	fputs("저장할 문자열을 입력하세요: ", stdout);
	if (!(fgets(str, sizeof str, stdin))) {
		fprintf(stderr, "입력 오류");
		return 1;
	}
```
- 문자열 입력 받아 str에 저장
```c
	FILE* fp = fopen("24-1-3result.txt", "w");
	if (!fp) {
		fprintf(stderr, "파일 열기 실패");
		return 2;
	}
```
- 작성할 텍스트파일을 쓰기모드로 스트림 생성. (처음에는 파일이 존재하지 않으므로 알아서 파일도 만들어줌.)
```c
	for (size_t i = 0; str[i] != '\0'; i++) {
		if (str[i] == ' ')
			fputc('\n', fp);
			continue;
		fputc(str[i], fp);
	}
```
- 한 글자씩 배열에서 꺼내서 파일에 쓰는데 공백 문자 있으면 '\n' 대신 쓰고 다음 문자로 넘어감.
```c
	if (fclose(fp) == EOF) {
		fprintf(stderr, "파일 닫기 실패");
		return 3;
	}
```
- 스트림 해제
```c
	return 0;
```
- 0을 반환하고 main 함수 정상 종료

### 실행결과
<img width="474" height="43" alt="image" src="https://github.com/user-attachments/assets/5db0dd67-14ac-4c56-b0b0-a43a25dd8296" />
<img width="98" height="109" alt="image" src="https://github.com/user-attachments/assets/0c10187a-8948-404e-845b-fe2c72f1e899" />

# 실습과제 4
```c
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)
```
- 문자(열) 입력 함수 경고 방지용 & 리턴값 관련 경고 방지용
```c
#include <stdio.h>
```
- stdio.h 헤더파일을 포함하라
```c
void transferChar(FILE* des, FILE* src);
```
- src 텍스트 파일에서 des 텍스트파일로 내용을 옮기는 함수
```c
int main(void)
```
- main 함수 시작
```c
	FILE* ifp = fopen("24-1-2test.txt", "r");
	if (!ifp) {
		fprintf(stderr, "파일 열기 실패");
		return 1;
	}
```
- 미리 작성해둔 파일에 대해 읽기모드로 스트림 생성
```c
	FILE* ofp = fopen("24-1-4result.txt", "w");
	if (!ofp) {
		fprintf(stderr, "파일 열기 실패");
		return 1;
	}
```
- 문자열을 복사받는 텍스트 파일에 대해 쓰기모드로 스트림 생성.
```c
	transferChar(ofp, ifp);
```
- ifp에서 ofp로 텍스트 내용을 옮기는 함수
```c
	if (fclose(ifp) == EOF) {
		fprintf(stderr, "파일 닫기 실패");
		return 3;
	}
	if (fclose(ofp) == EOF) {
		fprintf(stderr, "파일 닫기 실패");
		return 3;
	}
```
- 스트림 해제
```c
	puts("내용 복붙 완료");
```
- 안내문 출력
```c
	return 0;
```
- 0을 반환하고 main 함수 정상 종료
```c
void transferChar(FILE* des, FILE* src)
```
- ch24-1p2 함수 재활용
```c
	int ch = 0;
	int after_period = 0;
```
- 문자 하나 저장할 변수. EOF 처리를 위해 int형으로 선언
- 마침표를 지났느지 안 지났는지 체크할 플래그 변수
```c
	while (1)
```
- 무한루프 시작
```c
		ch = fgetc(src);
		if (ch == EOF) 
			break;
```
- 문자 하나 가져와서 파일 끝이면 무한 루프 종료
```c
		if (after_period)
```
- 마침표를 지나면
```c
			after_period = 0;
```
- 일단 플래그를 끄고
```c
			if (ch == ' ')
```
- 마침표 다음 문자가 공백이면
```c
				continue;
```
- 출력하지 않고 다음 문자로 넘어감
```c
		fputc(ch, des);
```
- 그렇지 않은 다른 경우에서는 그냥 des텍스트 파일에 받은 문자를 씀
```c
		if (ch == '.') {
			fputc('\n', des);
			after_period = 1;
		}
```
-  ch에 들어온 문자가 마침표이면 일단 \n des텍스파일에 쓰고, 플래그 세움

### 실행결과 
<img width="168" height="42" alt="image" src="https://github.com/user-attachments/assets/6076f3e4-b431-4899-9260-0b2a29a131d0" />
<img width="213" height="123" alt="image" src="https://github.com/user-attachments/assets/57d3cd45-a259-4b17-9ecf-8978bc15437f" />







