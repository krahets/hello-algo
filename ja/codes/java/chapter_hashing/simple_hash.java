/**
 * File: simple_hash.java
 * Created Time: 2023-06-21
 * Author: krahets (krahets@163.com)
 */

package chapter_hashing;

import java.nio.charset.StandardCharsets;

public class simple_hash {
    /* 加算ハッシュ */
    static int addHash(String key) {
        long hash = 0;
        final int MODULUS = 1000000007;
        for (char c : key.toCharArray()) {
            hash = (hash + (int) c) % MODULUS;
        }
        return (int) hash;
    }

    /* 乗算ハッシュ */
    static int mulHash(String key) {
        long hash = 0;
        final int MODULUS = 1000000007;
        for (char c : key.toCharArray()) {
            hash = (31 * hash + (int) c) % MODULUS;
        }
        return (int) hash;
    }

    /* XOR ハッシュ */
    static int xorHash(String key) {
        int hash = 0;
        final int MODULUS = 1000000007;
        for (byte b : key.getBytes(StandardCharsets.UTF_8)) {
            hash ^= Byte.toUnsignedInt(b);
        }
        return hash % MODULUS;
    }

    /* 回転ハッシュ */
    static int rotHash(String key) {
        long hash = 0;
        final int MODULUS = 1000000007;
        for (char c : key.toCharArray()) {
            hash = ((hash << 4) ^ (hash >> 28) ^ (int) c) % MODULUS;
        }
        return (int) hash;
    }

    public static void main(String[] args) {
        String key = "Hello 算法";

        int hash = addHash(key);
        System.out.println("加算ハッシュの値は " + hash);

        hash = mulHash(key);
        System.out.println("乗算ハッシュの値は " + hash);

        hash = xorHash(key);
        System.out.println("XOR ハッシュの値は " + hash);

        hash = rotHash(key);
        System.out.println("回転ハッシュの値は " + hash);
    }
}
