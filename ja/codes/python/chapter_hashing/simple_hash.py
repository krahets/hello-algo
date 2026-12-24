"""
File: simple_hash.py
Created Time: 2023-06-15
Author: krahets (krahets@163.com)
"""


def add_hash(key: str) -> int:
    """加算ハッシュ"""
    hash = 0
    modulus = 1000000007
    for c in key:
        hash += ord(c)
    return hash % modulus


def mul_hash(key: str) -> int:
    """乗算ハッシュ"""
    hash = 0
    modulus = 1000000007
    for c in key:
        hash = 31 * hash + ord(c)
    return hash % modulus


def xor_hash(key: str) -> int:
    """XOR ハッシュ"""
    hash = 0
    modulus = 1000000007
    for c in key:
        hash ^= ord(c)
    return hash % modulus


def rot_hash(key: str) -> int:
    """回転ハッシュ"""
    hash = 0
    modulus = 1000000007
    for c in key:
        hash = ((hash << 4) | (hash >> 28)) & 0xFFFFFFFF
        hash = (hash ^ ord(c)) % modulus
    return hash


"""Driver Code"""
if __name__ == "__main__":
    key = "Hello Algo"

    hash = add_hash(key)
    print(f"加算ハッシュの値は {hash}")

    hash = mul_hash(key)
    print(f"乗算ハッシュの値は {hash}")

    hash = xor_hash(key)
    print(f"XOR ハッシュの値は {hash}")

    hash = rot_hash(key)
    print(f"回転ハッシュの値は {hash}")
