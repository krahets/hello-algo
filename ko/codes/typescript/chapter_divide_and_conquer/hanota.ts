/**
 * File: hanota.ts
 * Created Time: 2023-07-30
 * Author: yuan0221 (yl1452491917@gmail.com)
 */

/* 원판 하나를 옮긴다 */
function move(src: number[], tar: number[]): void {
    // src 맨 위의 원판 하나를 꺼낸다
    const pan = src.pop();
    // 원판을 tar 맨 위에 놓는다
    tar.push(pan);
}

/* 하노이의 탑 문제 f(i)를 푼다 */
function dfs(i: number, src: number[], buf: number[], tar: number[]): void {
    // 옮길 원판이 없으면 바로 반환한다
    if (i <= 0) {
        return;
    }
    // 옮길 원판이 하나뿐이면 src에서 tar로 바로 옮긴다
    if (i === 1) {
        move(src, tar);
        return;
    }
    // 부분 문제 f(i-1): tar를 보조 기둥으로 써서 src 위의 원판 i-1개를 buf로 옮긴다
    dfs(i - 1, src, tar, buf);
    // 부분 문제 f(1): src 맨 위의 원판을 tar로 옮긴다
    move(src, tar);
    // 부분 문제 f(i-1): src를 보조 기둥으로 써서 buf 위의 원판 i-1개를 tar로 옮긴다
    dfs(i - 1, buf, src, tar);
}

/* 하노이의 탑 문제 풀기 */
function solveHanota(A: number[], B: number[], C: number[]): void {
    const n = A.length;
    // B를 보조 기둥으로 써서 A 위의 원판 n개를 C로 옮긴다
    dfs(n, A, B, C);
}

/* 실행 코드 */
// 리스트의 끝이 기둥의 맨 위에 해당한다
const A = [5, 4, 3, 2, 1];
const B = [];
const C = [];
console.log('초기 상태:');
console.log(`A = ${JSON.stringify(A)}`);
console.log(`B = ${JSON.stringify(B)}`);
console.log(`C = ${JSON.stringify(C)}`);

solveHanota(A, B, C);

console.log('원판 이동 완료 후:');
console.log(`A = ${JSON.stringify(A)}`);
console.log(`B = ${JSON.stringify(B)}`);
console.log(`C = ${JSON.stringify(C)}`);
