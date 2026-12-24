=begin
File: n_queens.rb
Created Time: 2024-05-21
Author: Xuan Khoa Tu Nguyen (ngxktuzkai2000@gmail.com)
=end

### バックトラッキングによる n クイーン問題 ###
def backtrack(row, n, state, res, cols, diags1, diags2)
  # すべての行に置いたら解を記録する
  if row == n
    res << state.map { |row| row.dup }
    return
  end

  # すべての列を調べる
  for col in 0...n
    # このマスを通る主対角線と副対角線を求める
    diag1 = row - col + n - 1
    diag2 = row + col
    # 枝刈り：このマスと同じ列、主対角線、副対角線にクイーンがあってはならない
    if !cols[col] && !diags1[diag1] && !diags2[diag2]
      # 試行：このマスにクイーンを置く
      state[row][col] = "Q"
      cols[col] = diags1[diag1] = diags2[diag2] = true
      # 次の行に置く
      backtrack(row + 1, n, state, res, cols, diags1, diags2)
      # 後戻り：このマスを空きに戻す
      state[row][col] = "#"
      cols[col] = diags1[diag1] = diags2[diag2] = false
    end
  end
end

### n クイーン問題を解く ###
def n_queens(n)
  # 空の盤面では、クイーンを 1 つも置かない方法が唯一の解となる
  return [[]] if n == 0
  # n*n の盤面を初期化する。'Q' はクイーン、'#' は空きマスを表す
  state = Array.new(n) { Array.new(n, "#") }
  cols = Array.new(n, false) # 各列にクイーンがあるか記録する
  diags1 = Array.new(2 * n - 1, false) # 各主対角線にクイーンがあるか記録する
  diags2 = Array.new(2 * n - 1, false) # 各副対角線にクイーンがあるか記録する
  res = []
  backtrack(0, n, state, res, cols, diags1, diags2)

  res
end

### 実行例 ###
if __FILE__ == $0
  n = 4
  res = n_queens(n)

  puts "盤面の一辺の長さ：#{n}"
  puts "クイーンの配置は全部で #{res.length} 通り"

  for state in res
    puts "--------------------"
    for row in state
      p row
    end
  end
end
