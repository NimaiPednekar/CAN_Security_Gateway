# AES (Advanced Encryption Standard)

Sources: \
[Understanding Cryptography](https://gnanavelrec.wordpress.com/wp-content/uploads/2019/06/2.understanding-cryptography-by-christof-paar-.pdf) \
         [Lecture 8: Advanced Encryption Standard (AES) by Christof Paar](https://www.youtube.com/watch?v=NHuibtoL_qk) \
         [CMAC: Cipher-Based Message Authentication](https://laoutaris.cc/blog/cmac_guide/) \
         [Counter Mode (CTR)](https://www.youtube.com/watch?v=zX0PZtqerCI)

## History
- Originally submitted as Rijndael by Joan Daemen and Vincent Rijmen and standardised by NIST in 2001 - replaced DES [Data Encryption Standard] after DES's 56-bit key became vulnerable to brute-force attacks and 3DES proved too slow in software.

## High Level View
- AES is a block cipher with input, output and a key.
- 128 bit input, key length can be 128/192/256 bits.
- Number of rounds depend on the key length.
- For 128 bit key length - 10 rounds.
      192 bit key length - 12 rounds.
      256 bit key length - 14 rounds.
- AES is a byte oriented cipher unlike DES which is bit oriented.

## Remarks
1) AES is by now the most important symmetric algorithm in the world.
2) NSA [National Security Agency] allows AES for classified data upto TOP SECRET with 192 or 256 bit key.

## Structure of AES
- AES is not a Feistel Cipher.
- AES encrypts all 128 bits of the data path in one round.

### AES Block Diagram
![Diagram](images/AES_BD.png)

- Each round consists of 4 layers.
    1) ByteSub      - provides confusion
    2) ShiftRow     - provides diffusion  
    3) MixCol       - provides diffusion
    4) Key addition
- Last round does not have the MixCol layer.
- At the beginning of AES and at the very end a subkey is added - "Key Whitening".

## Internals of AES
- **What happens inside the layers ?**
![Diagram](images/AES_Round_Functions.png)

- The 128 bit data path is split into 16 bytes.

- Consider x1 as input of 128 bits (all zeros), the algo will produce y1 as output.
- Consider another x2 as input of 128 bits (1 followed by all zeros), the algo will produce y2 as output.
- We dont want y1 to look similar to y2, in other words there should be no correlation between y1 and y2.
- This concept is called diffusion at an algorithm level.

### Byte Substitution Layer 

- S(A<sub>i</sub>) = B<sub>i</sub> 
- All 16 S-boxes are identical.

**Operations within the S-Box**
![Diagram](images/AES_SBox.png)

**S-Box Table**
![Diagram](images/AES_S_Box_Table.png)

Note that this table directly gives B<sub>i</sub> and **not** B<sup>'</sup><sub>i</sub>

- Ex: \
    A<sub>i</sub> = C2 (hex) = (X, Y) = 1100 0010 \
    B<sub>i</sub> = S(A<sub>i</sub>) = 2F (hex) = 0010 1111

**How is the S-Box Table constructed ?**

- Ex: \
    A<sub>i</sub> = 1100 0010 \
    A<sub>i</sub> = X<sup>7</sup> + X<sup>6</sup> + X<sup>1</sup> \
    B<sub>i</sub> = X<sup>5</sup> + X<sup>4</sup> + X<sup>3</sup> + X<sup>2</sup> + X<sup>1</sup> \
    A<sub>i</sub> * B<sub>i</sub> = 1 mod P(x) \
    where P(x) = AES Irreducible Plynomial

### Shift Rows Layer 

- Very systematic if we write the state (i.e., the 16 byte of the data path) as a 4x4 matrix

![Diagram](images/AES_ShiftRows.png)

### Mix Column Layer

- Ex: 1st MixCol Box 

![Diagram](images/AES_MixColumn.png)

- Remember all B<sub>i</sub>, C<sub>i</sub> and constants are bytes.
- (.) is GF(2<sup>8</sup>) multiplication and (+) is GF(2<sup>8</sup>) addition.
- 01 = 0000 0001 <-> 1 (in GF(2<sup>8</sup>) representation).
- 02 = 0000 0010 <-> X
- 03 - 0000 0011 <-> X + 1

## AES-CTR Mode

- Normal AES-128 is a rigid 16-byte mechanism. It takes 16-bytes in and spits out 16 bytes.
- In the POV of our CAN Communication:
    - A CAN frame can hold at most 8 bytes in the payload. 16 bytes cannot be squeezed into 8 bytes.
    - If, for example headlights are off (0x00), normal AES encrypts 0x00 to the same ciphertext everytime. This makes it easier for the attacker to attack.
- To solve these problems, we use AES-CTR [Counter Mode].
- AES-CTR converts a block cipher into a stream cipher.
- Feeds a unique sequence of 128-bit Counter Blocks into the forward block cipher to generate a pseudorandom keystream.
- This keystream is then XORed with the plaintext.
- Every input block must match the block size of the cipher [128 bits for AES] and is typically partitioned into two fields. \
    T<sub>i</sub> = Nonce || Counter.
- Nonce [Initialization Vector]: A value chosen once per message (for example, 64 bits or 96 bits) to ensure different messages under the same key start from different counter spaces. The Nonce does not need to be kept secret; it is routinely transmitted alongside the ciphertext.
- Block Counter: A monotonic integer occupying the remaining bits (for example, 64 bits or 32 bits) that increments by 1 for each successive block within the same message:
    
    Counter<sub>i+1</sub> = (Counter<sub>i</sub> + 1) mod 2<sup>m</sup> \
    
    where m is the bit-width of the counter field. If a single message exceeds 2<sup>m</sup> blocks, the counter wraps around and repeats an earlier T<sub>i</sub>, breaking security.
- We only XOR the first 'u' bytes of the 16-byte keystream and throw away the rest. That is why CTR can encrypt an exact number of bytes without expanding it to 16 bytes.
- If two messages ever share the same counter block under the same key, an attacker can XOR both ciphertexts to cancel out the keystream completely.
- CTR gives confidentiality only. Flipping bit k in the ciphertext silently flips bit k in the decrypted plaintext, which is why CTR must be paired with CMAC.

### AES-CTR Encryption
![Diagram](images/AES-CTREncrypt.png)

### AES-CTR Decryption
![Diagram](images/AES_CTRDecrypt.png)

## AES-CMAC

- HMAC builds a message authentication code from a hash function.
- CMAC [Cipher-based Message Authentication Code] build one from a block cipher instead.
- Useful for systems already having AES on hand. These systems do not want the overhead of a seperate hash function implementation just for authentication.
- Why build a MAC from a Block Cipher?
    - A block cipher like AES already provides a strong, well-studied pseudorandom permutation. 
    - CMAC’s insight is that this same primitive, with a clever chaining construction, can produce a secure MAC without needing to also implement or verify a separate hash function.
- Simply running a block cipher in CBC mode and taking the last ciphertext block as a MAC, traditionally called “CBC-MAC”, has a real, well-known weakness: it’s only secure for fixed-length messages.
- Two messages of different lengths, chosen carefully, can be combined to forge a valid MAC for a third message the attacker never had a legitimate tag for.

### How CMAC Works

```text
  Chunk 1 (16B)          Chunk 2 (16B)          Final Chunk (16B)
       │                      │                        │
       ▼                      ▼                        ▼
0 ──► (⊕) ──► [AES] ───────► (⊕) ──► [AES] ─────────► (⊕) ◄── K1 (if full) or K2 (if padded)
                                                       │
                                                       ▼
                                                     [AES] ──► 16-Byte CMAC Tag
```


1) Derive two subkeys, K1 and K2, from the main key.
2) Split the message into 16-byte chunks.
3) Run standard CBC-style chaining: XOR each block into the running state, then encrypt with AES, feeding the result into the next block.
4) For the final block: If the message length is an exact multiple of the block size, XOR the last block with K1 before the final encryption. If its not a full block (including the empty-message case), pad it with a single **1** bit followed by zeros, then XOR with K2 instead.
5) The final AES-encrypted block is the CMAC tag.

- This subkey-based handling of the final block, using a different derived key depending on whether padding was needed, is exactly what prevents the length-manipulation forgery that plain CBC-MAC is vulnerable to.

### Subkey Generation

1) Encrypt an all-zero block with AES under the main key: L = AES(key, 0).
2) K1 is left shifted by one bit; if L’s most significant bit was 1, XOR the result with a fixed constant Rb (0x87 in the last byte, zero elsewhere) to keep the result within the correct algebraic structure.
3) K2 is derived from K1 using the exact same shift-and-conditionally-XOR process.

- This construction (based on doubling in a finite field) guarantees K1 and K2 are always well-defined, non-trivial values, deterministically derived from the main key alone. No extra secret material is needed.
