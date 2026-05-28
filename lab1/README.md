# Lab 1 — SHA-1

This lab contains a C++ implementation of the SHA-1 cryptographic hash function.

SHA-1 is not an encryption algorithm. It is a hash function.  
It transforms an input message of any length into a fixed-size 160-bit hash value.

The result is usually written as 40 hexadecimal characters.

```text
160 bits = 20 bytes = 40 hex characters
```

## How it works

The input text is first converted into bytes.

After that, the message is padded according to the SHA-1 rules:

1. one `1` bit is added;
2. zero bits are added;
3. the original message length is added at the end.

After padding, the message length becomes a multiple of 512 bits.

Then each 512-bit block is processed separately.

Each block is split into 16 words of 32 bits.  
These 16 words are expanded into 80 words.

SHA-1 uses five 32-bit variables:

```text
h0, h1, h2, h3, h4
```

Together they form the final 160-bit hash:

```text
5 × 32 bits = 160 bits
```

The main part of the algorithm consists of 80 steps divided into 4 rounds:

```text
Round 1: steps 0–19
Round 2: steps 20–39
Round 3: steps 40–59
Round 4: steps 60–79
```

Each round uses its own logical function and constant.  
The algorithm uses bitwise operations, XOR, AND, OR, NOT, modular addition, and cyclic left rotation.