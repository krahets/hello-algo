"""
File: edit_distancde.py
Created Time: 2023-07-04
Author: krahets (krahets@163.com)
"""


def edit_distance_dfs(s: str, t: str, i: int, j: int) -> int:
    """Редакционное расстояние: полный перебор"""
    # Если s и t пусты, вернуть 0
    if i == 0 and j == 0:
        return 0
    # Если s пуста, вернуть длину t
    if i == 0:
        return j
    # Если t пуста, вернуть длину s
    if j == 0:
        return i
    # Если символы совпадают, пропустить оба
    if s[i - 1] == t[j - 1]:
        return edit_distance_dfs(s, t, i - 1, j - 1)
    # Минимум правок равен 1 плюс минимум по трём вариантам: вставка, удаление и замена
    insert = edit_distance_dfs(s, t, i, j - 1)
    delete = edit_distance_dfs(s, t, i - 1, j)
    replace = edit_distance_dfs(s, t, i - 1, j - 1)
    # Вернуть минимальное число правок
    return min(insert, delete, replace) + 1


def edit_distance_dfs_mem(s: str, t: str, mem: list[list[int]], i: int, j: int) -> int:
    """Редакционное расстояние: поиск с мемоизацией"""
    # Если s и t пусты, вернуть 0
    if i == 0 and j == 0:
        return 0
    # Если s пуста, вернуть длину t
    if i == 0:
        return j
    # Если t пуста, вернуть длину s
    if j == 0:
        return i
    # Если результат сохранён, сразу вернуть его
    if mem[i][j] != -1:
        return mem[i][j]
    # Если символы совпадают, пропустить оба
    if s[i - 1] == t[j - 1]:
        mem[i][j] = edit_distance_dfs_mem(s, t, mem, i - 1, j - 1)
        return mem[i][j]
    # Минимум правок равен 1 плюс минимум по трём вариантам: вставка, удаление и замена
    insert = edit_distance_dfs_mem(s, t, mem, i, j - 1)
    delete = edit_distance_dfs_mem(s, t, mem, i - 1, j)
    replace = edit_distance_dfs_mem(s, t, mem, i - 1, j - 1)
    # Сохранить и вернуть минимальное число правок
    mem[i][j] = min(insert, delete, replace) + 1
    return mem[i][j]


def edit_distance_dp(s: str, t: str) -> int:
    """Редакционное расстояние: динамическое программирование"""
    n, m = len(s), len(t)
    dp = [[0] * (m + 1) for _ in range(n + 1)]
    # Переход: первая строка и первый столбец
    for i in range(1, n + 1):
        dp[i][0] = i
    for j in range(1, m + 1):
        dp[0][j] = j
    # Переход: остальные строки и столбцы
    for i in range(1, n + 1):
        for j in range(1, m + 1):
            if s[i - 1] == t[j - 1]:
                # Если символы совпадают, пропустить оба
                dp[i][j] = dp[i - 1][j - 1]
            else:
                # Минимум правок равен 1 плюс минимум по трём вариантам: вставка, удаление и замена
                dp[i][j] = min(dp[i][j - 1], dp[i - 1][j], dp[i - 1][j - 1]) + 1
    return dp[n][m]


def edit_distance_dp_comp(s: str, t: str) -> int:
    """Редакционное расстояние: динамическое программирование с экономией памяти"""
    n, m = len(s), len(t)
    dp = [0] * (m + 1)
    # Переход: первая строка
    for j in range(1, m + 1):
        dp[j] = j
    # Переход: остальные строки
    for i in range(1, n + 1):
        # Переход: первый столбец
        leftup = dp[0]  # Временно сохранить dp[i-1, j-1]
        dp[0] += 1
        # Переход: остальные столбцы
        for j in range(1, m + 1):
            temp = dp[j]
            if s[i - 1] == t[j - 1]:
                # Если символы совпадают, пропустить оба
                dp[j] = leftup
            else:
                # Минимум правок равен 1 плюс минимум по трём вариантам: вставка, удаление и замена
                dp[j] = min(dp[j - 1], dp[j], leftup) + 1
            leftup = temp  # Обновить значение dp[i-1, j-1] для следующей итерации
    return dp[m]


"""Driver Code"""
if __name__ == "__main__":
    test_mem = [[-1] * 4 for _ in range(4)]
    assert edit_distance_dfs_mem("bat", "cat", test_mem, 3, 3) == 1
    assert test_mem[2][2] == test_mem[3][3] == 1

    s = "bag"
    t = "pack"
    n, m = len(s), len(t)

    # Полный перебор
    res = edit_distance_dfs(s, t, n, m)
    print(f"Для преобразования {s} в {t} требуется минимум правок: {res}.")

    # Поиск с мемоизацией
    mem = [[-1] * (m + 1) for _ in range(n + 1)]
    res = edit_distance_dfs_mem(s, t, mem, n, m)
    print(f"Для преобразования {s} в {t} требуется минимум правок: {res}.")

    # Динамическое программирование
    res = edit_distance_dp(s, t)
    print(f"Для преобразования {s} в {t} требуется минимум правок: {res}.")

    # Динамическое программирование с экономией памяти
    res = edit_distance_dp_comp(s, t)
    print(f"Для преобразования {s} в {t} требуется минимум правок: {res}.")
