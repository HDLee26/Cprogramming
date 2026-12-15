## 배열 병합
- C에서는 새 배열을 만들고 복사하는 작업
### 복붙하기
```c
#include <stdio.h>
void merge(int*, int, int*, int, int*);
void printArray(int*, int);
int main() 
{
    int a[] = { 1, 2, 3 };
    int b[] = { 4, 5, 6 };
    int result[sizeof(a) / sizeof(a[0])
        + sizeof(b) / sizeof(b[0])];
    // sizeof() 연산은 컴파일 시 상수식이 됨

    int sizeA = sizeof(a) / sizeof(a[0]);
    int sizeB = sizeof(b) / sizeof(b[0]);
    int sizeResult = sizeA + sizeB;
    
    merge(a, sizeA, b, sizeB, result);
    printArray(result, sizeResult);

    return 0;
}
// 배열 합병
void merge(int a[], int sizeA, int b[], int sizeB, int result[]) 
{
    // a 복사
    for (int i = 0; i < sizeA; i++) 
        result[i] = a[i];
    
    // b 복사
    for (int i = 0; i < sizeB; i++) 
        result[sizeA + i] = b[i];
}
// 배열의 원소 출력
void printArray(int arr[], int size)
{
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i]);
}

```
- C에서 const는 "값의 수정을 막는다"는 의미임. 컴파일 시 상수가 되는 것이 아님.

# 배열 원소 정렬
## 선택 정렬
```
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main(void)
{
    int arr[SIZE];

    srand((unsigned int)time(NULL));

    printf("정렬 전: ");
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100 + 1;  // 1~100 사이의 정수
        printf("%d ", arr[i]);
    }
    printf("\n");

    for (int i = 0; i < SIZE - 1; i++) {
        int maxIndex = i;  // 아직 정렬하지 않은 구간의 첫 위치

        // arr[i]부터 배열 끝까지에서 최댓값의 위치 찾기
        for (int j = i + 1; j < SIZE; j++) {
            if (arr[j] > arr[maxIndex]) {
                maxIndex = j;
            }
        }

        // 찾은 최댓값을 현재 구간의 맨 앞에 놓기
        int temp = arr[i];
        arr[i] = arr[maxIndex];
        arr[maxIndex] = temp;
    }

    printf("정렬 후: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}
```
- 비교할 원소 중에서 가장 큰 걸 배열 앞에 둠. 나머지 원소에 대해서 계속 반복.
- 원본 배열을 보존해야 하면 원소들을 새 배열에 통째로 복사하고 새 배열을 정렬하면 됨.

```
# 원소 순위 매기기
```
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main(void)
{
    int arr[SIZE];
    int rank[SIZE];

    srand((unsigned int)time(NULL));

    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100 + 1;  // 1~100 사이의 정수
    }

    for (int i = 0; i < SIZE; i++) {
        rank[i] = 1;  // 자기보다 큰 값이 없으면 1위

        for (int j = 0; j < SIZE; j++) {
            if (arr[j] > arr[i]) {
                rank[i]++;
            }
        }
    }

    printf("인덱스\t값\t순위\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d\t%d\t%d위\n", i, arr[i], rank[i]);
    }

    return 0;
}
```
- 각 원소의 순위는 '자기보다 큰 원소의 개수' + 1 임.

### 동적 할당 // 26.10.07 나중에 배우고 업데이트
