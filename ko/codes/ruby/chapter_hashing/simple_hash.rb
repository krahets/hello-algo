=begin
File: simple_hash.rb
Created Time: 2024-04-14
Author: Xuan Khoa Tu Nguyen (ngxktuzkai2000@gmail.com)
=end

### 덧셈 해시 ###
def add_hash(key)
  hash = 0
  modulus = 1_000_000_007

  key.each_char { |c| hash += c.ord }

  hash % modulus
end

### 곱셈 해시 ###
def mul_hash(key)
  hash = 0
  modulus = 1_000_000_007

  key.each_char { |c| hash = 31 * hash + c.ord }

  hash % modulus
end

### XOR 해시 ###
def xor_hash(key)
  hash = 0
  modulus = 1_000_000_007

  key.each_char { |c| hash ^= c.ord }

  hash % modulus
end

### 회전 해시 ###
def rot_hash(key)
  hash = 0
  modulus = 1_000_000_007

  key.each_char do |c|
    hash = ((hash << 4) | (hash >> 28)) & 0xFFFFFFFF
    hash = (hash ^ c.ord) % modulus
  end

  hash
end

### 실행 예제 ###
if __FILE__ == $0
  key = "Hello Algo"

  hash = add_hash(key)
  puts "덧셈 해시값: #{hash}"

  hash = mul_hash(key)
  puts "곱셈 해시값: #{hash}"

  hash = xor_hash(key)
  puts "XOR 해시값: #{hash}"

  hash = rot_hash(key)
  puts "회전 해시값: #{hash}"
end
