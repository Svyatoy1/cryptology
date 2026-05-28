# Lab 2 — Lucifer

This lab contains a C++ implementation of the Lucifer symmetric block cipher.

Lucifer is a block cipher. It encrypts data block by block.  
Unlike SHA-1, Lucifer is reversible: encrypted data can be decrypted back using the same key.

In this implementation:

```text
Block size: 128 bits = 16 bytes
Key size:   128 bits = 16 bytes
Rounds:     16
```

## How it works

The input text is first converted into bytes.

Since Lucifer works with 16-byte blocks, the program adds padding if the message length is not a multiple of 16.

Each 16-byte block is divided into two halves:

```text
Left half  = 8 bytes
Right half = 8 bytes
```

Then each block goes through 16 rounds of transformation.

In each round:

1. one half of the block is processed;
2. S-box substitution is applied;
3. the result is mixed with key bytes using XOR;
4. bit permutation is performed;
5. the result modifies the other half of the block;
6. the halves change their roles.

This structure is similar to a Feistel-like network.  
One half of the block is used to transform the other half, and the same key is used for encryption and decryption.
