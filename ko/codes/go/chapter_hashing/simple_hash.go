// File: simple_hash.go
// Created Time: 2023-06-23
// Author: Reanon (793584285@qq.com)

package chapter_hashing

import "math/bits"

/* 덧셈 해시 */
func addHash(key string) int {
	var hash int64
	var modulus int64

	modulus = 1000000007
	for _, b := range []byte(key) {
		hash = (hash + int64(b)) % modulus
	}
	return int(hash)
}

/* 곱셈 해시 */
func mulHash(key string) int {
	var hash int64
	var modulus int64

	modulus = 1000000007
	for _, b := range []byte(key) {
		hash = (31*hash + int64(b)) % modulus
	}
	return int(hash)
}

/* XOR 해시 */
func xorHash(key string) int {
	hash := 0
	modulus := 1000000007
	for _, b := range []byte(key) {
		hash ^= int(b)
	}
	return hash % modulus
}

/* 회전 해시 */
func rotHash(key string) int {
	var hash uint32
	const modulus = 1000000007
	for _, b := range []byte(key) {
		hash = (bits.RotateLeft32(hash, 4) ^ uint32(b)) % modulus
	}
	return int(hash)
}
