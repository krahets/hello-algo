/**
 * File: simple_hash.kt
 * Created Time: 2024-01-25
 * Author: curtishd (1023632660@qq.com)
 */

package chapter_hashing

/* Additive hashing */
fun addHash(key: String): Int {
    var hash = 0L
    val MODULUS = 1000000007
    for (c in key.toCharArray()) {
        hash = (hash + c.code) % MODULUS
    }
    return hash.toInt()
}

/* Multiplicative hashing */
fun mulHash(key: String): Int {
    var hash = 0L
    val MODULUS = 1000000007
    for (c in key.toCharArray()) {
        hash = (31 * hash + c.code) % MODULUS
    }
    return hash.toInt()
}

/* XOR hashing */
fun xorHash(key: String): Int {
    var hash = 0
    val MODULUS = 1000000007
    for (b in key.toByteArray(Charsets.UTF_8)) {
        hash = hash xor (b.toInt() and 0xff)
    }
    return hash % MODULUS
}

/* Rotation hashing */
fun rotHash(key: String): Int {
    var hash = 0L
    val MODULUS = 1000000007
    for (c in key.toCharArray()) {
        hash = ((hash shl 4) xor (hash shr 28) xor c.code.toLong()) % MODULUS
    }
    return hash.toInt()
}

/* Driver code */
fun main() {
    val key = "Hello 算法"

    var hash = addHash(key)
    println("Additive hash value: $hash")

    hash = mulHash(key)
    println("Multiplicative hash value: $hash")

    hash = xorHash(key)
    println("XOR hash value: $hash")

    hash = rotHash(key)
    println("Rotation hash value: $hash")
}