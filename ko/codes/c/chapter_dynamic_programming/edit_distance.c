/**
 * File: edit_distance.c
 * Created Time: 2023-10-02
 * Author: Zuoxun (845242523@qq.com)
 */

#include "../utils/common.h"
#include <stdint.h>

/* 최솟값 구하기 */
int myMin(int a, int b) {
    return a < b ? a : b;
}

/* 편집 거리: 완전 탐색 */
int editDistanceDFS(const uint32_t *s, const uint32_t *t, int i, int j) {
    // s와 t가 모두 비어 있으면 0을 반환한다
    if (i == 0 && j == 0)
        return 0;
    // s가 비어 있으면 t의 길이를 반환한다
    if (i == 0)
        return j;
    // t가 비어 있으면 s의 길이를 반환한다
    if (j == 0)
        return i;
    // 두 문자가 같으면 둘 다 건너뛴다
    if (s[i - 1] == t[j - 1])
        return editDistanceDFS(s, t, i - 1, j - 1);
    // 최소 편집 횟수 = 삽입, 삭제, 교체 후 남은 편집 횟수의 최솟값 + 1
    int insert = editDistanceDFS(s, t, i, j - 1);
    int del = editDistanceDFS(s, t, i - 1, j);
    int replace = editDistanceDFS(s, t, i - 1, j - 1);
    // 최소 편집 횟수 반환
    return myMin(myMin(insert, del), replace) + 1;
}

/* 편집 거리: 메모이제이션 탐색 */
int editDistanceDFSMem(const uint32_t *s, const uint32_t *t, int memCols, int **mem, int i, int j) {
    // s와 t가 모두 비어 있으면 0을 반환한다
    if (i == 0 && j == 0)
        return 0;
    // s가 비어 있으면 t의 길이를 반환한다
    if (i == 0)
        return j;
    // t가 비어 있으면 s의 길이를 반환한다
    if (j == 0)
        return i;
    // 기록이 있으면 바로 반환한다
    if (mem[i][j] != -1)
        return mem[i][j];
    // 두 문자가 같으면 둘 다 건너뛴다
    if (s[i - 1] == t[j - 1])
        return editDistanceDFSMem(s, t, memCols, mem, i - 1, j - 1);
    // 최소 편집 횟수 = 삽입, 삭제, 교체 후 남은 편집 횟수의 최솟값 + 1
    int insert = editDistanceDFSMem(s, t, memCols, mem, i, j - 1);
    int del = editDistanceDFSMem(s, t, memCols, mem, i - 1, j);
    int replace = editDistanceDFSMem(s, t, memCols, mem, i - 1, j - 1);
    // 최소 편집 횟수를 기록하고 반환한다
    mem[i][j] = myMin(myMin(insert, del), replace) + 1;
    return mem[i][j];
}

/* 편집 거리: 동적 계획법 */
int editDistanceDP(const uint32_t *s, const uint32_t *t, int n, int m) {
    int **dp = malloc((n + 1) * sizeof(int *));
    for (int i = 0; i <= n; i++) {
        dp[i] = calloc(m + 1, sizeof(int));
    }
    // 상태 전이: 첫 행과 첫 열
    for (int i = 1; i <= n; i++) {
        dp[i][0] = i;
    }
    for (int j = 1; j <= m; j++) {
        dp[0][j] = j;
    }
    // 상태 전이: 나머지 행과 열
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s[i - 1] == t[j - 1]) {
                // 두 문자가 같으면 둘 다 건너뛴다
                dp[i][j] = dp[i - 1][j - 1];
            } else {
                // 최소 편집 횟수 = 삽입, 삭제, 교체 후 남은 편집 횟수의 최솟값 + 1
                dp[i][j] = myMin(myMin(dp[i][j - 1], dp[i - 1][j]), dp[i - 1][j - 1]) + 1;
            }
        }
    }
    int res = dp[n][m];
    // 메모리 해제
    for (int i = 0; i <= n; i++) {
        free(dp[i]);
    }
    free(dp);
    return res;
}

/* 편집 거리: 공간 최적화 동적 계획법 */
int editDistanceDPComp(const uint32_t *s, const uint32_t *t, int n, int m) {
    int *dp = calloc(m + 1, sizeof(int));
    // 상태 전이: 첫 행
    for (int j = 1; j <= m; j++) {
        dp[j] = j;
    }
    // 상태 전이: 나머지 행
    for (int i = 1; i <= n; i++) {
        // 상태 전이: 첫 열
        int leftup = dp[0]; // dp[i-1, j-1] 임시 저장
        dp[0] = i;
        // 상태 전이: 나머지 열
        for (int j = 1; j <= m; j++) {
            int temp = dp[j];
            if (s[i - 1] == t[j - 1]) {
                // 두 문자가 같으면 둘 다 건너뛴다
                dp[j] = leftup;
            } else {
                // 최소 편집 횟수 = 삽입, 삭제, 교체 후 남은 편집 횟수의 최솟값 + 1
                dp[j] = myMin(myMin(dp[j - 1], dp[j]), leftup) + 1;
            }
            leftup = temp; // 다음 반복에서 쓸 dp[i-1, j-1] 값으로 갱신한다
        }
    }
    int res = dp[m];
    // 메모리 해제
    free(dp);
    return res;
}

/* 실행 예제 */
int main() {
    const uint32_t s[] = U"bag";
    const uint32_t t[] = U"pack";
    int n = sizeof(s) / sizeof(s[0]) - 1;
    int m = sizeof(t) / sizeof(t[0]) - 1;

    // 완전 탐색
    int res = editDistanceDFS(s, t, n, m);
    printf("최소 편집 횟수는 %d회입니다\n", res);

    // 메모이제이션 탐색
    int **mem = malloc((n + 1) * sizeof(int *));
    for (int i = 0; i <= n; i++) {
        mem[i] = malloc((m + 1) * sizeof(int));
        memset(mem[i], -1, (m + 1) * sizeof(int));
    }
    res = editDistanceDFSMem(s, t, m + 1, mem, n, m);
    printf("최소 편집 횟수는 %d회입니다\n", res);
    // 메모리 해제
    for (int i = 0; i <= n; i++) {
        free(mem[i]);
    }
    free(mem);

    // 동적 계획법
    res = editDistanceDP(s, t, n, m);
    printf("최소 편집 횟수는 %d회입니다\n", res);

    // 공간 최적화 동적 계획법
    res = editDistanceDPComp(s, t, n, m);
    printf("최소 편집 횟수는 %d회입니다\n", res);

    return 0;
}
