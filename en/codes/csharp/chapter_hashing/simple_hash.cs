/**
* File: simple_hash.cs
* Created Time: 2023-06-26
* Author: hpstory (hpstory1024@163.com)
*/

namespace hello_algo.chapter_hashing;

public class simple_hash {
    /* Additive hashing */
    int AddHash(string key) {
        long hash = 0;
        const int MODULUS = 1000000007;
        foreach (char c in key) {
            hash = (hash + c) % MODULUS;
        }
        return (int)hash;
    }

    /* Multiplicative hashing */
    int MulHash(string key) {
        long hash = 0;
        const int MODULUS = 1000000007;
        foreach (char c in key) {
            hash = (31 * hash + c) % MODULUS;
        }
        return (int)hash;
    }

    /* XOR hashing */
    int XorHash(string key) {
        int hash = 0;
        const int MODULUS = 1000000007;
        foreach (byte b in System.Text.Encoding.UTF8.GetBytes(key)) {
            hash ^= b;
        }
        return hash % MODULUS;
    }

    /* Rotation hashing */
    int RotHash(string key) {
        long hash = 0;
        const int MODULUS = 1000000007;
        foreach (char c in key) {
            hash = ((hash << 4) ^ (hash >> 28) ^ c) % MODULUS;
        }
        return (int)hash;
    }

    [Test]
    public void Test() {
        string key = "Hello 算法";

        int hash = AddHash(key);
        Console.WriteLine("Additive hash value: " + hash);

        hash = MulHash(key);
        Console.WriteLine("Multiplicative hash value: " + hash);

        hash = XorHash(key);
        Console.WriteLine("XOR hash value: " + hash);

        hash = RotHash(key);
        Console.WriteLine("Rotation hash value: " + hash);
    }
}
