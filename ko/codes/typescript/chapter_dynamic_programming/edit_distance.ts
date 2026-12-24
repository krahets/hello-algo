/**
 * File: edit_distance.ts
 * Created Time: 2023-08-23
 * Author: Gaofer Chou (gaofer-chou@qq.com)
 */

/* 편집 거리: 완전 탐색 */
function editDistanceDFS(s: string[], t: string[], i: number, j: number): number {
    // s와 t가 모두 비어 있으면 0을 반환한다
    if (i === 0 && j === 0) return 0;

    // s가 비어 있으면 t의 길이를 반환한다
    if (i === 0) return j;

    // t가 비어 있으면 s의 길이를 반환한다
    if (j === 0) return i;

    // 두 문자가 같으면 둘 다 건너뛴다
    if (s[i - 1] === t[j - 1])
        return editDistanceDFS(s, t, i - 1, j - 1);

    // 최소 편집 횟수 = 삽입, 삭제, 교체 후 남은 편집 횟수의 최솟값 + 1
    const insert = editDistanceDFS(s, t, i, j - 1);
    const del = editDistanceDFS(s, t, i - 1, j);
    const replace = editDistanceDFS(s, t, i - 1, j - 1);
    // 최소 편집 횟수 반환
    return Math.min(insert, del, replace) + 1;
}

/* 편집 거리: 메모이제이션 탐색 */
function editDistanceDFSMem(
    s: string[],
    t: string[],
    mem: Array<Array<number>>,
    i: number,
    j: number
): number {
    // s와 t가 모두 비어 있으면 0을 반환한다
    if (i === 0 && j === 0) return 0;

    // s가 비어 있으면 t의 길이를 반환한다
    if (i === 0) return j;

    // t가 비어 있으면 s의 길이를 반환한다
    if (j === 0) return i;

    // 기록이 있으면 바로 반환한다
    if (mem[i][j] !== -1) return mem[i][j];

    // 두 문자가 같으면 둘 다 건너뛴다
    if (s[i - 1] === t[j - 1])
        return editDistanceDFSMem(s, t, mem, i - 1, j - 1);

    // 최소 편집 횟수 = 삽입, 삭제, 교체 후 남은 편집 횟수의 최솟값 + 1
    const insert = editDistanceDFSMem(s, t, mem, i, j - 1);
    const del = editDistanceDFSMem(s, t, mem, i - 1, j);
    const replace = editDistanceDFSMem(s, t, mem, i - 1, j - 1);
    // 최소 편집 횟수를 기록하고 반환한다
    mem[i][j] = Math.min(insert, del, replace) + 1;
    return mem[i][j];
}

/* 편집 거리: 동적 계획법 */
function editDistanceDP(s: string[], t: string[]): number {
    const n = s.length,
        m = t.length;
    const dp = Array.from({ length: n + 1 }, () =>
        Array.from({ length: m + 1 }, () => 0)
    );
    // 상태 전이: 첫 행과 첫 열
    for (let i = 1; i <= n; i++) {
        dp[i][0] = i;
    }
    for (let j = 1; j <= m; j++) {
        dp[0][j] = j;
    }
    // 상태 전이: 나머지 행과 열
    for (let i = 1; i <= n; i++) {
        for (let j = 1; j <= m; j++) {
            if (s[i - 1] === t[j - 1]) {
                // 두 문자가 같으면 둘 다 건너뛴다
                dp[i][j] = dp[i - 1][j - 1];
            } else {
                // 최소 편집 횟수 = 삽입, 삭제, 교체 후 남은 편집 횟수의 최솟값 + 1
                dp[i][j] =
                    Math.min(dp[i][j - 1], dp[i - 1][j], dp[i - 1][j - 1]) + 1;
            }
        }
    }
    return dp[n][m];
}

/* 편집 거리: 공간 최적화 동적 계획법 */
function editDistanceDPComp(s: string[], t: string[]): number {
    const n = s.length,
        m = t.length;
    const dp = new Array(m + 1).fill(0);
    // 상태 전이: 첫 행
    for (let j = 1; j <= m; j++) {
        dp[j] = j;
    }
    // 상태 전이: 나머지 행
    for (let i = 1; i <= n; i++) {
        // 상태 전이: 첫 열
        let leftup = dp[0]; // dp[i-1, j-1] 임시 저장
        dp[0] = i;
        // 상태 전이: 나머지 열
        for (let j = 1; j <= m; j++) {
            const temp = dp[j];
            if (s[i - 1] === t[j - 1]) {
                // 두 문자가 같으면 둘 다 건너뛴다
                dp[j] = leftup;
            } else {
                // 최소 편집 횟수 = 삽입, 삭제, 교체 후 남은 편집 횟수의 최솟값 + 1
                dp[j] = Math.min(dp[j - 1], dp[j], leftup) + 1;
            }
            leftup = temp; // 다음 반복에서 쓸 dp[i-1, j-1] 값으로 갱신한다
        }
    }
    return dp[m];
}

/* 실행 예제 */
const source = 'bag';
const target = 'pack';
const s = Array.from(source);
const t = Array.from(target);
const n = s.length,
    m = t.length;

// 완전 탐색
let res = editDistanceDFS(s, t, n, m);
console.log(`문자열 ${source}에서 ${target}까지 최소 편집 횟수는 ${res}회`);

// 메모이제이션 탐색
const mem = Array.from({ length: n + 1 }, () =>
    Array.from({ length: m + 1 }, () => -1)
);
res = editDistanceDFSMem(s, t, mem, n, m);
console.log(`문자열 ${source}에서 ${target}까지 최소 편집 횟수는 ${res}회`);

// 동적 계획법
res = editDistanceDP(s, t);
console.log(`문자열 ${source}에서 ${target}까지 최소 편집 횟수는 ${res}회`);

// 공간 최적화 동적 계획법
res = editDistanceDPComp(s, t);
console.log(`문자열 ${source}에서 ${target}까지 최소 편집 횟수는 ${res}회`);

export {};
