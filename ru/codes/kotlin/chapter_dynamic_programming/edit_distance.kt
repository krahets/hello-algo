/**
 * File: edit_distance.kt
 * Created Time: 2024-01-25
 * Author: curtishd (1023632660@qq.com)
 */

package chapter_dynamic_programming

import kotlin.math.min

/* Редакционное расстояние: полный перебор */
fun editDistanceDFS(
    s: IntArray,
    t: IntArray,
    i: Int,
    j: Int
): Int {
    // Если s и t пусты, вернуть 0
    if (i == 0 && j == 0) return 0
    // Если s пуста, вернуть длину t
    if (i == 0) return j
    // Если t пуста, вернуть длину s
    if (j == 0) return i
    // Если символы совпадают, пропустить оба
    if (s[i - 1] == t[j - 1]) return editDistanceDFS(s, t, i - 1, j - 1)
    // Минимум правок равен 1 плюс минимум по трём вариантам: вставка, удаление и замена
    val insert = editDistanceDFS(s, t, i, j - 1)
    val delete = editDistanceDFS(s, t, i - 1, j)
    val replace = editDistanceDFS(s, t, i - 1, j - 1)
    // Вернуть минимальное число правок
    return min(min(insert, delete), replace) + 1
}

/* Редакционное расстояние: поиск с мемоизацией */
fun editDistanceDFSMem(
    s: IntArray,
    t: IntArray,
    mem: Array<IntArray>,
    i: Int,
    j: Int
): Int {
    // Если s и t пусты, вернуть 0
    if (i == 0 && j == 0) return 0
    // Если s пуста, вернуть длину t
    if (i == 0) return j
    // Если t пуста, вернуть длину s
    if (j == 0) return i
    // Если результат сохранён, сразу вернуть его
    if (mem[i][j] != -1) return mem[i][j]
    // Если символы совпадают, пропустить оба
    if (s[i - 1] == t[j - 1]) return editDistanceDFSMem(s, t, mem, i - 1, j - 1)
    // Минимум правок равен 1 плюс минимум по трём вариантам: вставка, удаление и замена
    val insert = editDistanceDFSMem(s, t, mem, i, j - 1)
    val delete = editDistanceDFSMem(s, t, mem, i - 1, j)
    val replace = editDistanceDFSMem(s, t, mem, i - 1, j - 1)
    // Сохранить и вернуть минимальное число правок
    mem[i][j] = min(min(insert, delete), replace) + 1
    return mem[i][j]
}

/* Редакционное расстояние: динамическое программирование */
fun editDistanceDP(s: IntArray, t: IntArray): Int {
    val n = s.size
    val m = t.size
    val dp = Array(n + 1) { IntArray(m + 1) }
    // Переход: первая строка и первый столбец
    for (i in 1..n) {
        dp[i][0] = i
    }
    for (j in 1..m) {
        dp[0][j] = j
    }
    // Переход: остальные строки и столбцы
    for (i in 1..n) {
        for (j in 1..m) {
            if (s[i - 1] == t[j - 1]) {
                // Если символы совпадают, пропустить оба
                dp[i][j] = dp[i - 1][j - 1]
            } else {
                // Минимум правок равен 1 плюс минимум по трём вариантам: вставка, удаление и замена
                dp[i][j] = min(min(dp[i][j - 1], dp[i - 1][j]), dp[i - 1][j - 1]) + 1
            }
        }
    }
    return dp[n][m]
}

/* Редакционное расстояние: динамическое программирование с экономией памяти */
fun editDistanceDPComp(s: IntArray, t: IntArray): Int {
    val n = s.size
    val m = t.size
    val dp = IntArray(m + 1)
    // Переход: первая строка
    for (j in 1..m) {
        dp[j] = j
    }
    // Переход: остальные строки
    for (i in 1..n) {
        // Переход: первый столбец
        var leftup = dp[0] // Временно сохранить dp[i-1, j-1]
        dp[0] = i
        // Переход: остальные столбцы
        for (j in 1..m) {
            val temp = dp[j]
            if (s[i - 1] == t[j - 1]) {
                // Если символы совпадают, пропустить оба
                dp[j] = leftup
            } else {
                // Минимум правок равен 1 плюс минимум по трём вариантам: вставка, удаление и замена
                dp[j] = min(min(dp[j - 1], dp[j]), leftup) + 1
            }
            leftup = temp // Обновить значение dp[i-1, j-1] для следующей итерации
        }
    }
    return dp[m]
}

/* Основная программа */
fun main() {
    val source = "bag"
    val target = "pack"
    val s = source.codePoints().toArray()
    val t = target.codePoints().toArray()
    val n = s.size
    val m = t.size

    // Полный перебор
    var res = editDistanceDFS(s, t, n, m)
    println("Для преобразования $source в $target требуется минимум правок: $res.")

    // Поиск с мемоизацией
    val mem = Array(n + 1) { IntArray(m + 1) }
    for (row in mem)
        row.fill(-1)
    res = editDistanceDFSMem(s, t, mem, n, m)
    println("Для преобразования $source в $target требуется минимум правок: $res.")

    // Динамическое программирование
    res = editDistanceDP(s, t)
    println("Для преобразования $source в $target требуется минимум правок: $res.")

    // Динамическое программирование с экономией памяти
    res = editDistanceDPComp(s, t)
    println("Для преобразования $source в $target требуется минимум правок: $res.")
}