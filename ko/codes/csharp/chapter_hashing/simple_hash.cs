/**
* File: simple_hash.cs
* Created Time: 2023-06-26
* Author: hpstory (hpstory1024@163.com)
*/

namespace hello_algo.chapter_hashing;

public class simple_hash {
    /* 덧셈 해시 */
    int AddHash(string key) {
        long hash = 0;
        const int MODULUS = 1000000007;
        foreach (char c in key) {
            hash = (hash + c) % MODULUS;
        }
        return (int)hash;
    }

    /* 곱셈 해시 */
    int MulHash(string key) {
        long hash = 0;
        const int MODULUS = 1000000007;
        foreach (char c in key) {
            hash = (31 * hash + c) % MODULUS;
        }
        return (int)hash;
    }

    /* XOR 해시 */
    int XorHash(string key) {
        int hash = 0;
        const int MODULUS = 1000000007;
        foreach (byte b in System.Text.Encoding.UTF8.GetBytes(key)) {
            hash ^= b;
        }
        return hash % MODULUS;
    }

    /* 회전 해시 */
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
        Console.WriteLine("덧셈 해시값: " + hash);

        hash = MulHash(key);
        Console.WriteLine("곱셈 해시값: " + hash);

        hash = XorHash(key);
        Console.WriteLine("XOR 해시값: " + hash);

        hash = RotHash(key);
        Console.WriteLine("회전 해시값: " + hash);
    }
}
