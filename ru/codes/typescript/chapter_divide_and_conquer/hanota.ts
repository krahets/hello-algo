/**
 * File: hanota.ts
 * Created Time: 2023-07-30
 * Author: yuan0221 (yl1452491917@gmail.com)
 */

/* Перенос одного диска */
function move(src: number[], tar: number[]): void {
    // Снимаем верхний диск с src
    const pan = src.pop();
    // Кладём диск на вершину tar
    tar.push(pan);
}

/* Решение задачи о ханойских башнях f(i) */
function dfs(i: number, src: number[], buf: number[], tar: number[]): void {
    // Если переносить нечего, сразу выходим
    if (i <= 0) {
        return;
    }
    // Если нужно перенести только один диск, перекладываем его с src сразу на tar
    if (i === 1) {
        move(src, tar);
        return;
    }
    // Подзадача f(i-1): переносим i-1 верхних дисков с src на buf с помощью tar
    dfs(i - 1, src, tar, buf);
    // Подзадача f(1): переносим верхний диск с src на tar
    move(src, tar);
    // Подзадача f(i-1): переносим i-1 верхних дисков с buf на tar с помощью src
    dfs(i - 1, buf, src, tar);
}

/* Решение задачи о ханойских башнях */
function solveHanota(A: number[], B: number[], C: number[]): void {
    const n = A.length;
    // Переносим n верхних дисков с A на C с помощью B
    dfs(n, A, B, C);
}

/* Основная программа */
// Последний элемент списка соответствует вершине стержня
const A = [5, 4, 3, 2, 1];
const B = [];
const C = [];
console.log('Исходное состояние:');
console.log(`A = ${JSON.stringify(A)}`);
console.log(`B = ${JSON.stringify(B)}`);
console.log(`C = ${JSON.stringify(C)}`);

solveHanota(A, B, C);

console.log('После переноса дисков:');
console.log(`A = ${JSON.stringify(A)}`);
console.log(`B = ${JSON.stringify(B)}`);
console.log(`C = ${JSON.stringify(C)}`);
