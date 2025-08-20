# 🔐 DES Algorithm in C

This project is an implementation of the **DES (Data Encryption Standard)** algorithm in the C programming language.  
It supports **file-based encryption and decryption** using a fixed key size of 64 bits (56 bits effective).

---

## ✨ Features

- ✅ DES algorithm implemented from scratch in C
- ✅ Encrypts and decrypts text files
- ✅ Implements all essential DES steps:
  - Initial and Final Permutation
  - Expansion, Substitution (S-boxes), and Permutation
  - Key Scheduling (16 subkeys)
  - Feistel Function (Rounds)
- ✅ Command-line based interface
- ✅ Lightweight and efficient

---

## ⚙️ Requirements

- GCC or any C compiler

---

## 🚀 Build & Run

### 1️⃣ Compile the program

```bash
gcc -O3 DES.c -o DES
```

### 2️⃣ Usage

2. **Required program usage:**
   #### Encrypt
   ```bash
   DES.exe "e" key plaintext ciphertext
   ```
   #### Decrypt
   ```bash
    DES.exe "d" key ciphertext plaintext
   ```
