=begin
File: simple_hash.rb
Created Time: 2024-04-14
Author: Xuan Khoa Tu Nguyen (ngxktuzkai2000@gmail.com)
=end

### Additive hashing ###
def add_hash(key)
  hash = 0
  modulus = 1_000_000_007

  key.each_char { |c| hash += c.ord }

  hash % modulus
end

### Multiplicative hashing ###
def mul_hash(key)
  hash = 0
  modulus = 1_000_000_007

  key.each_char { |c| hash = 31 * hash + c.ord }

  hash % modulus
end

### XOR hashing ###
def xor_hash(key)
  hash = 0
  modulus = 1_000_000_007

  key.each_char { |c| hash ^= c.ord }

  hash % modulus
end

### Rotation hashing ###
def rot_hash(key)
  hash = 0
  modulus = 1_000_000_007

  key.each_char do |c|
    hash = ((hash << 4) | (hash >> 28)) & 0xFFFFFFFF
    hash = (hash ^ c.ord) % modulus
  end

  hash
end

### Driver code ###
if __FILE__ == $0
  key = "Hello Algo"

  hash = add_hash(key)
  puts "Additive hash value: #{hash}"

  hash = mul_hash(key)
  puts "Multiplicative hash value: #{hash}"

  hash = xor_hash(key)
  puts "XOR hash value: #{hash}"

  hash = rot_hash(key)
  puts "Rotation hash value: #{hash}"
end
