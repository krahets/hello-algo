/*
 * File: edit_distance.rs
 * Created Time: 2023-07-09
 * Author: codingonion (coderonion@gmail.com)
 */

/* 編輯距離：暴力搜尋 */
fn edit_distance_dfs(s: &[char], t: &[char], i: usize, j: usize) -> i32 {
    // 若 s 和 t 皆為空字串，回傳 0
    if i == 0 && j == 0 {
        return 0;
    }
    // 若 s 為空字串，回傳 t 的長度
    if i == 0 {
        return j as i32;
    }
    // 若 t 為空字串，回傳 s 的長度
    if j == 0 {
        return i as i32;
    }
    // 若兩個字元相同，直接跳過這兩個字元
    if s[i - 1] == t[j - 1] {
        return edit_distance_dfs(s, t, i - 1, j - 1);
    }
    // 最少編輯步數 = 插入、刪除、取代三種操作對應的最少步數中的最小值 + 1
    let insert = edit_distance_dfs(s, t, i, j - 1);
    let delete = edit_distance_dfs(s, t, i - 1, j);
    let replace = edit_distance_dfs(s, t, i - 1, j - 1);
    // 回傳最少編輯步數
    std::cmp::min(std::cmp::min(insert, delete), replace) + 1
}

/* 編輯距離：記憶化搜尋 */
fn edit_distance_dfs_mem(s: &[char], t: &[char], mem: &mut Vec<Vec<i32>>, i: usize, j: usize) -> i32 {
    // 若 s 和 t 皆為空字串，回傳 0
    if i == 0 && j == 0 {
        return 0;
    }
    // 若 s 為空字串，回傳 t 的長度
    if i == 0 {
        return j as i32;
    }
    // 若 t 為空字串，回傳 s 的長度
    if j == 0 {
        return i as i32;
    }
    // 若已有紀錄，直接回傳該值
    if mem[i][j] != -1 {
        return mem[i][j];
    }
    // 若兩個字元相同，直接跳過這兩個字元
    if s[i - 1] == t[j - 1] {
        return edit_distance_dfs_mem(s, t, mem, i - 1, j - 1);
    }
    // 最少編輯步數 = 插入、刪除、取代三種操作對應的最少步數中的最小值 + 1
    let insert = edit_distance_dfs_mem(s, t, mem, i, j - 1);
    let delete = edit_distance_dfs_mem(s, t, mem, i - 1, j);
    let replace = edit_distance_dfs_mem(s, t, mem, i - 1, j - 1);
    // 記錄並回傳最少編輯步數
    mem[i][j] = std::cmp::min(std::cmp::min(insert, delete), replace) + 1;
    mem[i][j]
}

/* 編輯距離：動態規劃 */
fn edit_distance_dp(s: &[char], t: &[char]) -> i32 {
    let (n, m) = (s.len(), t.len());
    let mut dp = vec![vec![0; m + 1]; n + 1];
    // 狀態轉移：第一列和第一欄
    for i in 1..=n {
        dp[i][0] = i as i32;
    }
    for j in 1..=m {
        dp[0][j] = j as i32;
    }
    // 狀態轉移：其餘各列與各欄
    for i in 1..=n {
        for j in 1..=m {
            if s[i - 1] == t[j - 1] {
                // 若兩個字元相同，直接跳過這兩個字元
                dp[i][j] = dp[i - 1][j - 1];
            } else {
                // 最少編輯步數 = 插入、刪除、取代三種操作對應的最少步數中的最小值 + 1
                dp[i][j] =
                    std::cmp::min(std::cmp::min(dp[i][j - 1], dp[i - 1][j]), dp[i - 1][j - 1]) + 1;
            }
        }
    }
    dp[n][m]
}

/* 編輯距離：空間最佳化後的動態規劃 */
fn edit_distance_dp_comp(s: &[char], t: &[char]) -> i32 {
    let (n, m) = (s.len(), t.len());
    let mut dp = vec![0; m + 1];
    // 狀態轉移：第一列
    for j in 1..=m {
        dp[j] = j as i32;
    }
    // 狀態轉移：其餘各列
    for i in 1..=n {
        // 狀態轉移：第一欄
        let mut leftup = dp[0]; // 暫存 dp[i-1, j-1]
        dp[0] = i as i32;
        // 狀態轉移：其餘各欄
        for j in 1..=m {
            let temp = dp[j];
            if s[i - 1] == t[j - 1] {
                // 若兩個字元相同，直接跳過這兩個字元
                dp[j] = leftup;
            } else {
                // 最少編輯步數 = 插入、刪除、取代三種操作對應的最少步數中的最小值 + 1
                dp[j] = std::cmp::min(std::cmp::min(dp[j - 1], dp[j]), leftup) + 1;
            }
            leftup = temp; // 更新為下一輪的 dp[i-1, j-1]
        }
    }
    dp[m]
}

/* 主程式 */
pub fn main() {
    let source = "bag";
    let target = "pack";
    let s: Vec<char> = source.chars().collect();
    let t: Vec<char> = target.chars().collect();
    let (n, m) = (s.len(), t.len());

    // 暴力搜尋
    let res = edit_distance_dfs(&s, &t, n, m);
    println!("將 {source} 改成 {target} 至少需要編輯 {res} 步");

    // 記憶化搜尋
    let mut mem = vec![vec![0; m + 1]; n + 1];
    for row in mem.iter_mut() {
        row.fill(-1);
    }
    let res = edit_distance_dfs_mem(&s, &t, &mut mem, n, m);
    println!("將 {source} 改成 {target} 至少需要編輯 {res} 步");

    // 動態規劃
    let res = edit_distance_dp(&s, &t);
    println!("將 {source} 改成 {target} 至少需要編輯 {res} 步");

    // 空間最佳化後的動態規劃
    let res = edit_distance_dp_comp(&s, &t);
    println!("將 {source} 改成 {target} 至少需要編輯 {res} 步");
}
