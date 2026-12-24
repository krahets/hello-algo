/*
 * File: edit_distance.rs
 * Created Time: 2023-07-09
 * Author: codingonion (coderonion@gmail.com)
 */

/* Edit distance with brute-force search */
fn edit_distance_dfs(s: &[char], t: &[char], i: usize, j: usize) -> i32 {
    // Return 0 if both s and t are empty
    if i == 0 && j == 0 {
        return 0;
    }
    // Return the length of t if s is empty
    if i == 0 {
        return j as i32;
    }
    // Return the length of s if t is empty
    if j == 0 {
        return i as i32;
    }
    // Skip both characters if they match
    if s[i - 1] == t[j - 1] {
        return edit_distance_dfs(s, t, i - 1, j - 1);
    }
    // Minimum edits = 1 + the smallest remaining edit count after an insertion, deletion, or replacement
    let insert = edit_distance_dfs(s, t, i, j - 1);
    let delete = edit_distance_dfs(s, t, i - 1, j);
    let replace = edit_distance_dfs(s, t, i - 1, j - 1);
    // Return the minimum number of edits
    std::cmp::min(std::cmp::min(insert, delete), replace) + 1
}

/* Edit distance with memoized search */
fn edit_distance_dfs_mem(s: &[char], t: &[char], mem: &mut Vec<Vec<i32>>, i: usize, j: usize) -> i32 {
    // Return 0 if both s and t are empty
    if i == 0 && j == 0 {
        return 0;
    }
    // Return the length of t if s is empty
    if i == 0 {
        return j as i32;
    }
    // Return the length of s if t is empty
    if j == 0 {
        return i as i32;
    }
    // Return the cached result if available
    if mem[i][j] != -1 {
        return mem[i][j];
    }
    // Skip both characters if they match
    if s[i - 1] == t[j - 1] {
        return edit_distance_dfs_mem(s, t, mem, i - 1, j - 1);
    }
    // Minimum edits = 1 + the smallest remaining edit count after an insertion, deletion, or replacement
    let insert = edit_distance_dfs_mem(s, t, mem, i, j - 1);
    let delete = edit_distance_dfs_mem(s, t, mem, i - 1, j);
    let replace = edit_distance_dfs_mem(s, t, mem, i - 1, j - 1);
    // Cache and return the minimum number of edits
    mem[i][j] = std::cmp::min(std::cmp::min(insert, delete), replace) + 1;
    mem[i][j]
}

/* Edit distance with dynamic programming */
fn edit_distance_dp(s: &[char], t: &[char]) -> i32 {
    let (n, m) = (s.len(), t.len());
    let mut dp = vec![vec![0; m + 1]; n + 1];
    // State transitions for the first row and column
    for i in 1..=n {
        dp[i][0] = i as i32;
    }
    for j in 1..=m {
        dp[0][j] = j as i32;
    }
    // State transitions for the remaining rows and columns
    for i in 1..=n {
        for j in 1..=m {
            if s[i - 1] == t[j - 1] {
                // Skip both characters if they match
                dp[i][j] = dp[i - 1][j - 1];
            } else {
                // Minimum edits = 1 + the smallest remaining edit count after an insertion, deletion, or replacement
                dp[i][j] =
                    std::cmp::min(std::cmp::min(dp[i][j - 1], dp[i - 1][j]), dp[i - 1][j - 1]) + 1;
            }
        }
    }
    dp[n][m]
}

/* Edit distance with space-optimized dynamic programming */
fn edit_distance_dp_comp(s: &[char], t: &[char]) -> i32 {
    let (n, m) = (s.len(), t.len());
    let mut dp = vec![0; m + 1];
    // State transitions for the first row
    for j in 1..=m {
        dp[j] = j as i32;
    }
    // State transitions for the remaining rows
    for i in 1..=n {
        // State transitions for the first column
        let mut leftup = dp[0]; // Save dp[i-1, j-1] temporarily
        dp[0] = i as i32;
        // State transitions for the remaining columns
        for j in 1..=m {
            let temp = dp[j];
            if s[i - 1] == t[j - 1] {
                // Skip both characters if they match
                dp[j] = leftup;
            } else {
                // Minimum edits = 1 + the smallest remaining edit count after an insertion, deletion, or replacement
                dp[j] = std::cmp::min(std::cmp::min(dp[j - 1], dp[j]), leftup) + 1;
            }
            leftup = temp; // Update the saved value to hold dp[i-1, j-1] for the next iteration
        }
    }
    dp[m]
}

/* Driver code */
pub fn main() {
    let source = "bag";
    let target = "pack";
    let s: Vec<char> = source.chars().collect();
    let t: Vec<char> = target.chars().collect();
    let (n, m) = (s.len(), t.len());

    // Brute-force search
    let res = edit_distance_dfs(&s, &t, n, m);
    println!("Changing {source} to {target} requires at least {res} edits");

    // Memoized search
    let mut mem = vec![vec![0; m + 1]; n + 1];
    for row in mem.iter_mut() {
        row.fill(-1);
    }
    let res = edit_distance_dfs_mem(&s, &t, &mut mem, n, m);
    println!("Changing {source} to {target} requires at least {res} edits");

    // Dynamic programming
    let res = edit_distance_dp(&s, &t);
    println!("Changing {source} to {target} requires at least {res} edits");

    // Space-optimized dynamic programming
    let res = edit_distance_dp_comp(&s, &t);
    println!("Changing {source} to {target} requires at least {res} edits");
}
