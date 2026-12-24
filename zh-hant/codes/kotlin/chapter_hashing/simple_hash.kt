/**
 * File: simple_hash.kt
 * Created Time: 2024-01-25
 * Author: curtishd (1023632660@qq.com)
 */

package chapter_hashing

/* 加法雜湊 */
fun addHash(key: String): Int {
    var hash = 0L
    val MODULUS = 1000000007
    for (c in key.toCharArray()) {
        hash = (hash + c.code) % MODULUS
    }
    return hash.toInt()
}

/* 乘法雜湊 */
fun mulHash(key: String): Int {
    var hash = 0L
    val MODULUS = 1000000007
    for (c in key.toCharArray()) {
        hash = (31 * hash + c.code) % MODULUS
    }
    return hash.toInt()
}

/* 互斥或雜湊 */
fun xorHash(key: String): Int {
    var hash = 0
    val MODULUS = 1000000007
    for (b in key.toByteArray(Charsets.UTF_8)) {
        hash = hash xor (b.toInt() and 0xff)
    }
    return hash % MODULUS
}

/* 旋轉雜湊 */
fun rotHash(key: String): Int {
    var hash = 0L
    val MODULUS = 1000000007
    for (c in key.toCharArray()) {
        hash = ((hash shl 4) xor (hash shr 28) xor c.code.toLong()) % MODULUS
    }
    return hash.toInt()
}

/* 主程式 */
fun main() {
    val key = "Hello 算法"

    var hash = addHash(key)
    println("加法雜湊值為 $hash")

    hash = mulHash(key)
    println("乘法雜湊值為 $hash")

    hash = xorHash(key)
    println("互斥或雜湊值為 $hash")

    hash = rotHash(key)
    println("旋轉雜湊值為 $hash")
}