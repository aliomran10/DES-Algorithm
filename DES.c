/*
Student Name                    Student ID

Ali Mahmoud Abdelhalim Omran    2000469
Ezzat Tarek Mohamed Alsayed     2001022
Mohamed Ali Fadl Kassem         2000965
Mohab Adel Mohamed Hassan       1900007
Aley Eldeen Amr Ali             2000915
*/

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <errno.h>
#include <sys/stat.h>

#define LB32_MASK   0x00000001
#define LB64_MASK   0x0000000000000001
#define L64_MASK    0x00000000ffffffff
#define H64_MASK    0xffffffff00000000
#define BLOCK_SIZE 8

/* Initial Permutation Table */
static char IP[] = {
    58, 50, 42, 34, 26, 18, 10,  2, 
    60, 52, 44, 36, 28, 20, 12,  4, 
    62, 54, 46, 38, 30, 22, 14,  6, 
    64, 56, 48, 40, 32, 24, 16,  8, 
    57, 49, 41, 33, 25, 17,  9,  1, 
    59, 51, 43, 35, 27, 19, 11,  3, 
    61, 53, 45, 37, 29, 21, 13,  5, 
    63, 55, 47, 39, 31, 23, 15,  7
};

/* Inverse Initial Permutation Table */
static char PI[] = {
    40,  8, 48, 16, 56, 24, 64, 32, 
    39,  7, 47, 15, 55, 23, 63, 31, 
    38,  6, 46, 14, 54, 22, 62, 30, 
    37,  5, 45, 13, 53, 21, 61, 29, 
    36,  4, 44, 12, 52, 20, 60, 28, 
    35,  3, 43, 11, 51, 19, 59, 27, 
    34,  2, 42, 10, 50, 18, 58, 26, 
    33,  1, 41,  9, 49, 17, 57, 25
};

/*Expansion table */
static char E[] = {
    32,  1,  2,  3,  4,  5,  
     4,  5,  6,  7,  8,  9,  
     8,  9, 10, 11, 12, 13, 
    12, 13, 14, 15, 16, 17, 
    16, 17, 18, 19, 20, 21, 
    20, 21, 22, 23, 24, 25, 
    24, 25, 26, 27, 28, 29, 
    28, 29, 30, 31, 32,  1
};

/* Post S-Box permutation */
static char P[] = {
    16,  7, 20, 21, 
    29, 12, 28, 17, 
     1, 15, 23, 26, 
     5, 18, 31, 10, 
     2,  8, 24, 14, 
    32, 27,  3,  9, 
    19, 13, 30,  6, 
    22, 11,  4, 25
};

/* The S-Box tables */
static char S[8][64] = {{
    /* S1 */
    14,  4, 13,  1,  2, 15, 11,  8,  3, 10,  6, 12,  5,  9,  0,  7,  
     0, 15,  7,  4, 14,  2, 13,  1, 10,  6, 12, 11,  9,  5,  3,  8,  
     4,  1, 14,  8, 13,  6,  2, 11, 15, 12,  9,  7,  3, 10,  5,  0, 
    15, 12,  8,  2,  4,  9,  1,  7,  5, 11,  3, 14, 10,  0,  6, 13
},{
    /* S2 */
    15,  1,  8, 14,  6, 11,  3,  4,  9,  7,  2, 13, 12,  0,  5, 10,  
     3, 13,  4,  7, 15,  2,  8, 14, 12,  0,  1, 10,  6,  9, 11,  5,  
     0, 14,  7, 11, 10,  4, 13,  1,  5,  8, 12,  6,  9,  3,  2, 15, 
    13,  8, 10,  1,  3, 15,  4,  2, 11,  6,  7, 12,  0,  5, 14,  9
},{
    /* S3 */
    10,  0,  9, 14,  6,  3, 15,  5,  1, 13, 12,  7, 11,  4,  2,  8,  
    13,  7,  0,  9,  3,  4,  6, 10,  2,  8,  5, 14, 12, 11, 15,  1,  
    13,  6,  4,  9,  8, 15,  3,  0, 11,  1,  2, 12,  5, 10, 14,  7,
     1, 10, 13,  0,  6,  9,  8,  7,  4, 15, 14,  3, 11,  5,  2, 12
},{
    /* S4 */
     7, 13, 14,  3,  0,  6,  9, 10,  1,  2,  8,  5, 11, 12,  4, 15,  
    13,  8, 11,  5,  6, 15,  0,  3,  4,  7,  2, 12,  1, 10, 14,  9,  
    10,  6,  9,  0, 12, 11,  7, 13, 15,  1,  3, 14,  5,  2,  8,  4,
     3, 15,  0,  6, 10,  1, 13,  8,  9,  4,  5, 11, 12,  7,  2, 14
},{
    /* S5 */
     2, 12,  4,  1,  7, 10, 11,  6,  8,  5,  3, 15, 13,  0, 14,  9, 
    14, 11,  2, 12,  4,  7, 13,  1,  5,  0, 15, 10,  3,  9,  8,  6, 
     4,  2,  1, 11, 10, 13,  7,  8, 15,  9, 12,  5,  6,  3,  0, 14, 
    11,  8, 12,  7,  1, 14,  2, 13,  6, 15,  0,  9, 10,  4,  5,  3
},{
    /* S6 */
    12,  1, 10, 15,  9,  2,  6,  8,  0, 13,  3,  4, 14,  7,  5, 11,
    10, 15,  4,  2,  7, 12,  9,  5,  6,  1, 13, 14,  0, 11,  3,  8,
     9, 14, 15,  5,  2,  8, 12,  3,  7,  0,  4, 10,  1, 13, 11,  6,
     4,  3,  2, 12,  9,  5, 15, 10, 11, 14,  1,  7,  6,  0,  8, 13
},{
    /* S7 */
     4, 11,  2, 14, 15,  0,  8, 13,  3, 12,  9,  7,  5, 10,  6,  1,
    13,  0, 11,  7,  4,  9,  1, 10, 14,  3,  5, 12,  2, 15,  8,  6,
     1,  4, 11, 13, 12,  3,  7, 14, 10, 15,  6,  8,  0,  5,  9,  2,
     6, 11, 13,  8,  1,  4, 10,  7,  9,  5,  0, 15, 14,  2,  3, 12
},{
    /* S8 */
    13,  2,  8,  4,  6, 15, 11,  1, 10,  9,  3, 14,  5,  0, 12,  7,
     1, 15, 13,  8, 10,  3,  7,  4, 12,  5,  6, 11,  0, 14,  9,  2,
     7, 11,  4,  1,  9, 12, 14,  2,  0,  6, 10, 13, 15,  3,  5,  8,
     2,  1, 14,  7,  4, 10,  8, 13, 15, 12,  9,  0,  3,  5,  6, 11
}};

/* Permuted Choice 1 Table */
static char PC1[] = {
    57, 49, 41, 33, 25, 17,  9,
     1, 58, 50, 42, 34, 26, 18,
    10,  2, 59, 51, 43, 35, 27,
    19, 11,  3, 60, 52, 44, 36,
    
    63, 55, 47, 39, 31, 23, 15,
     7, 62, 54, 46, 38, 30, 22,
    14,  6, 61, 53, 45, 37, 29,
    21, 13,  5, 28, 20, 12,  4
};

/* Permuted Choice 2 Table */
static char PC2[] = {
    14, 17, 11, 24,  1,  5,
     3, 28, 15,  6, 21, 10,
    23, 19, 12,  4, 26,  8,
    16,  7, 27, 20, 13,  2,
    41, 52, 31, 37, 47, 55,
    30, 40, 51, 45, 33, 48,
    44, 49, 39, 56, 34, 53,
    46, 42, 50, 36, 29, 32
};

/* Iteration Shift Array */
static char iteration_shift[] = {
 /* 1   2   3   4   5   6   7   8   9  10  11  12  13  14  15  16 */
    1,  1,  2,  2,  2,  2,  2,  2,  1,  2,  2,  2,  2,  2,  2,  1
};

unsigned char* load_file(const char *fn, int *len);
int save_file(const char *fn, unsigned char *data, int len);
uint64_t des(uint64_t plaintext, uint64_t key, char mode);
uint64_t hex_to_uint64(const char *hex) {
    uint64_t value = 0;
    for (int i = 0; i < 16; i++) {
        value <<= 4; // Shift left by 4 bits
        if (hex[i] >= '0' && hex[i] <= '9') {
            value |= (hex[i] - '0');
        } else if (hex[i] >= 'a' && hex[i] <= 'f') {
            value |= (hex[i] - 'a' + 10);
        } else if (hex[i] >= 'A' && hex[i] <= 'F') {
            value |= (hex[i] - 'A' + 10);
        } else {
            fprintf(stderr, "Invalid hex character: %c\n", hex[i]);
            exit(EXIT_FAILURE);
        }
    }
    return value;
}

int main(int argc, char **argv) 
{
    if (argc != 5) {
        fprintf(stderr, "Usage: %s <mode> <key_file> <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    char mode = argv[1][0]; // 'e' for encryption, 'd' for decryption
    if (mode != 'e' && mode != 'd') {
        fprintf(stderr, "Invalid mode: use 'e' for encryption or 'd' for decryption\n");
        return 1;
    }

    // Load key file
    int key_len = 0;
    unsigned char *key_data = load_file(argv[2], &key_len);
    if (!key_data || key_len != 16) { // Expecting a 16-character hex string (64-bit key)
        fprintf(stderr, "Error loading key or invalid key length\n");
        return 1;
    }

    // Convert the hexadecimal key from string format
    uint64_t key = hex_to_uint64((char *)key_data);
    free(key_data);

    // Load input file (plaintext or ciphertext depending on mode)
    int input_len = 0;
    unsigned char *input_data = load_file(argv[3], &input_len);
    if (!input_data) {
        fprintf(stderr, "Error loading input file\n");
        return 1;
    }

    // Ensure input length is a multiple of 8 for DES (64-bit block size)
    if (input_len % 8 != 0) {
        fprintf(stderr, "Input file size must be a multiple of 8 bytes\n");
        free(input_data);
        return 1;
    }

    // Allocate buffer for the output data
    unsigned char *output_data = (unsigned char *)malloc(input_len);
    if (!output_data) {
        fprintf(stderr, "Memory allocation failed\n");
        free(input_data);
        return 1;
    }

    // Process each 64-bit block
    for (int i = 0; i < input_len; i += 8) {
        uint64_t block = 0;
        for (int j = 0; j < 8; j++) {
            block = (block << 8) | input_data[i + j];
        }

        // Encrypt or decrypt the block
        uint64_t processed_block = des(block, key, mode);

        // Store the result in the output buffer
        for (int j = 7; j >= 0; j--) {
        output_data[i + j] = (unsigned char)(processed_block & 0xFF);
        processed_block >>= 8;
        }
    }

    // Save output file
    if (!save_file(argv[4], output_data, input_len)) {
        fprintf(stderr, "Error saving output file\n");
        free(input_data);
        free(output_data);
        return 1;
    }

    // Free allocated memory and exit
    free(input_data);
    free(output_data);
    return 0;
}


unsigned char* load_file(const char *fn, int *len)
{
	struct stat info={0};
	int ret=stat(fn, &info);
	if(ret)//inaccessible
		return 0;
	FILE *fsrc=fopen(fn, "rb");
	if(!fsrc)//inaccessible
		return 0;
	unsigned char * data=(unsigned char *)malloc(info.st_size);//remember to free(data) at the end
	if(!data)//out of memory
	{
		exit(1);
		return 0;
	}
	size_t nread=fread(data, 1, info.st_size, fsrc);
	fclose(fsrc);
	*len=(int)nread;
	return data;
}

//Use this code to write files:
int save_file(const char *fn, unsigned char *data, int len)
{
	FILE *fdst=fopen(fn, "wb");
	if(!fdst)
		return 0;
	fwrite(data, 1, len, fdst);
	fclose(fdst);
	return 1;
}

uint64_t des(uint64_t plaintext, uint64_t key, char mode) {
    
    int round, bit;  // Loop counters
    
    // 8-bit values for row and column in the S-box lookup
    char sboxRow, sboxCol;

    // 28-bit halves of the key schedule
    uint32_t leftKeyHalf = 0;
    uint32_t rightKeyHalf = 0;

    // 32-bit halves of the data block (left and right)
    uint32_t leftDataHalf = 0;
    uint32_t rightDataHalf = 0;
    uint32_t sboxOutput = 0;
    uint32_t fFunctionOutput = 0;
    uint32_t tempData = 0;

    // 48-bit subkeys for each round
    uint64_t roundKeys[16] = {0};
    uint64_t expandedRightHalf = 0;

    // 56-bit intermediate keys during the key schedule
    uint64_t permutedChoice1 = 0;
    uint64_t permutedChoice2 = 0;

    // 64-bit intermediate results during encryption/decryption
    uint64_t initialPermResult = 0;
    uint64_t inversePermResult = 0;
    uint64_t preOutputBlock = 0;

    // Initial permutation on the plaintext
    for (round = 0; round < 64; round++) {
        initialPermResult <<= 1;
        initialPermResult |= (plaintext >> (64 - IP[round])) & LB64_MASK;
    }

    // Split the permuted result into left and right halves
    leftDataHalf = (uint32_t)(initialPermResult >> 32) & L64_MASK;
    rightDataHalf = (uint32_t)(initialPermResult & L64_MASK);

    // Initial permutation on the key
    for (round = 0; round < 56; round++) {
        permutedChoice1 <<= 1;
        permutedChoice1 |= (key >> (64 - PC1[round])) & LB64_MASK;
    }

    // Split the key into two 28-bit halves
    leftKeyHalf = (uint32_t)((permutedChoice1 >> 28) & 0x0FFFFFFF);
    rightKeyHalf = (uint32_t)(permutedChoice1 & 0x0FFFFFFF);

    // Generate 16 round keys
    for (round = 0; round < 16; round++) {
        // Left-shift both halves according to the schedule
        for (bit = 0; bit < iteration_shift[round]; bit++) {
            leftKeyHalf = (0x0FFFFFFF & (leftKeyHalf << 1)) | (0x00000001 & (leftKeyHalf >> 27));
            rightKeyHalf = (0x0FFFFFFF & (rightKeyHalf << 1)) | (0x00000001 & (rightKeyHalf >> 27));
        }

        // Combine the two halves into a 56-bit value
        permutedChoice2 = (((uint64_t)leftKeyHalf) << 28) | (uint64_t)rightKeyHalf;

        // Apply PC2 to generate a 48-bit round key
        roundKeys[round] = 0;
        for (bit = 0; bit < 48; bit++) {
            roundKeys[round] <<= 1;
            roundKeys[round] |= (permutedChoice2 >> (56 - PC2[bit])) & LB64_MASK;
        }
    }

    // Perform the 16 rounds of encryption or decryption
    for (round = 0; round < 16; round++) {
        expandedRightHalf = 0;

        // Expand the 32-bit right half to 48 bits
        for (bit = 0; bit < 48; bit++) {
            expandedRightHalf <<= 1;
            expandedRightHalf |= (uint64_t)((rightDataHalf >> (32 - E[bit])) & LB32_MASK);
        }

        // XOR with the appropriate round key
        if (mode == 'd') {
            expandedRightHalf ^= roundKeys[15 - round];  // Decryption
        } else {
            expandedRightHalf ^= roundKeys[round];  // Encryption
        }

        // S-Box substitution
        sboxOutput = 0;
        for (bit = 0; bit < 8; bit++) {
            sboxRow = (char)((expandedRightHalf & (0x0000840000000000 >> 6 * bit)) >> (42 - 6 * bit));
            sboxRow = (sboxRow >> 4) | (sboxRow & 0x01);

            sboxCol = (char)((expandedRightHalf & (0x0000780000000000 >> 6 * bit)) >> (43 - 6 * bit));

            sboxOutput <<= 4;
            sboxOutput |= (uint32_t)(S[bit][16 * sboxRow + sboxCol] & 0x0F);
        }

        // Apply the P permutation
        fFunctionOutput = 0;
        for (bit = 0; bit < 32; bit++) {
            fFunctionOutput <<= 1;
            fFunctionOutput |= (sboxOutput >> (32 - P[bit])) & LB32_MASK;
        }

        // XOR with the left half and swap
        tempData = rightDataHalf;
        rightDataHalf = leftDataHalf ^ fFunctionOutput;
        leftDataHalf = tempData;
    }

    // Combine the two halves into the pre-output block
    preOutputBlock = (((uint64_t)rightDataHalf) << 32) | (uint64_t)leftDataHalf;

    // Apply the inverse initial permutation
    for (round = 0; round < 64; round++) {
        inversePermResult <<= 1;
        inversePermResult |= (preOutputBlock >> (64 - PI[round])) & LB64_MASK;
    }

    // Return the final 64-bit block after all transformations
    return inversePermResult;
}