// 4바이트보다 큰 16진수 정수 받기
// 문자열로 입력 받고 정수로 바꿈
#include <stdio.h>
#include <string.h>

#define MAX_BYTES 64

// 16진수 문자 하나를 16진수 정수로 변환
int hex_value(char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;

    return -1;  // 16진수 문자가 아님
}

int main(void)
{
    // 16진수 128자리(64 B) + 0x + '\n' + '\0'
    char input[MAX_BYTES * 2 + 4];
    unsigned char mem[MAX_BYTES];
    size_t len = 0;   // 문자열 길이
    size_t count = 0; // 정수 길이

    fputs("16진수를 입력하시오: ", stdout);
    if (fgets(input, sizeof input, stdin) == NULL)
        return 1;
    input[strcspn(input, "\n")] = '\0';

    // 0x 또는 0X가 있으면 건너뜀
    const char* digits = input;
    if (digits[0] == '0' && (digits[1] == 'x' || digits[1] == 'X'))
        digits += 2;

    len = strlen(digits);
    if (len == 0 || len > MAX_BYTES * 2) {
        puts("16진수를 1~128자리로 입력하세요.");
        return 1;
    }

    // 오른쪽부터 두 자리씩 읽어 한 바이트로 저장
    while (len > 0) {
        int low = hex_value(digits[--len]);
        // 두 자리가 다 안 찰 수도 있어서 윗자리 아랫자리 나눠둠
        int high = 0;
        if (len > 0)
            high = hex_value(digits[--len]);

        if (low < 0 || high < 0) {
            puts("16진수가 아닌 문자가 있습니다.");
            return 1;
        }

        mem[count++] = (unsigned char)(high * 16 + low);
    }

    fputs("리틀엔디안: ", stdout);
    for (size_t i = 0; i < count; i++)
        printf("%02x ", (unsigned int)mem[i]);
    putchar('\n');

    return 0;
}
