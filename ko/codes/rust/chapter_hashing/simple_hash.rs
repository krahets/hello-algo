/*
 * File: simple_hash.rs
 * Created Time: 2023-09-07
 * Author: night-cruise (2586447362@qq.com)
 */

/* 덧셈 해시 */
fn add_hash(key: &str) -> i32 {
    let mut hash = 0_i64;
    const MODULUS: i64 = 1000000007;

    for c in key.chars() {
        hash = (hash + c as i64) % MODULUS;
    }

    hash as i32
}

/* 곱셈 해시 */
fn mul_hash(key: &str) -> i32 {
    let mut hash = 0_i64;
    const MODULUS: i64 = 1000000007;

    for c in key.chars() {
        hash = (31 * hash + c as i64) % MODULUS;
    }

    hash as i32
}

/* XOR 해시 */
fn xor_hash(key: &str) -> i32 {
    let mut hash = 0_i64;
    const MODULUS: i64 = 1000000007;

    for b in key.bytes() {
        hash ^= b as i64;
    }

    (hash % MODULUS) as i32
}

/* 회전 해시 */
fn rot_hash(key: &str) -> i32 {
    let mut hash = 0_i64;
    const MODULUS: i64 = 1000000007;

    for c in key.chars() {
        hash = ((hash << 4) ^ (hash >> 28) ^ c as i64) % MODULUS;
    }

    hash as i32
}

/* 실행 예제 */
fn main() {
    let key = "Hello Algo";

    let hash = add_hash(key);
    println!("덧셈 해시값: {hash}");

    let hash = mul_hash(key);
    println!("곱셈 해시값: {hash}");

    let hash = xor_hash(key);
    println!("XOR 해시값: {hash}");

    let hash = rot_hash(key);
    println!("회전 해시값: {hash}");
}
