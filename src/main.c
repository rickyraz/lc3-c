#include <stdio.h>
#define MEMORY_MAX ( 1 << 16 ) // 65536 locations, each of which is 16 bits wide  atau 128 KB secara byte.
#include <stdint.h>

// array berisi 65536 slot, dan setiap slot berukuran 16-bit unsigned integer.
uint16_t memory[MEMORY_MAX]; ;
// memory[]    ≈ memory[index]

// memory
//   |
//   v

// +-------------+----------+
// | index       | value    |
// +-------------+----------+
// | memory[0]   | 16-bit   |
// | memory[1]   | 16-bit   |
// | memory[2]   | 16-bit   |
// | ...         | ...      |
// | memory[65535] | 16-bit |
// +-------------+----------+

// registers R0-R7, PC (Program Counter), COND (Condition Flags) , total 10 registers
// each of which is 16 bits wide 
enum
{
    R_R0 = 0,
    R_R1,
    R_R2,
    R_R3,
    R_R4,
    R_R5,
    R_R6,
    R_R7,
    R_PC,
    R_COND,
    R_COUNT
};

uint16_t reg[R_COUNT];



// opcodes for the LC-3 instruction set architecture 
// LC-3 has 16 opcodes, which are represented as 4-bit binary numbers (0 to 15)
// Each opcode corresponds to a specific instruction that the LC-3 can execute, such as ADD, AND, NOT, etc.
// The opcodes are used to identify the type of instruction being executed and determine how the instruction should be processed by the LC-3's control unit.
enum
{
    OP_BR = 0, /* branch */
    OP_ADD,    /* add  */
    OP_LD,     /* load */
    OP_ST,     /* store */
    OP_JSR,    /* jump register */
    OP_AND,    /* bitwise and */
    OP_LDR,    /* load register */
    OP_STR,    /* store register */
    OP_RTI,    /* unused */
    OP_NOT,    /* bitwise not */
    OP_LDI,    /* load indirect */
    OP_STI,    /* store indirect */
    OP_JMP,    /* jump */
    OP_RES,    /* reserved (unused) */
    OP_LEA,    /* load effective address */
    OP_TRAP    /* execute trap */
};

// +-----------------------------+
// |            LC-3 VM          |
// +-----------------------------+

//   MEMORY                         REGISTERS
//   besar                          kecil tapi cepat
//   banyak alamat                  sedikit slot
//   simpan program/data            simpan nilai kerja CPU

// +-------------+                 +-------------+
// | memory[0]   |                 | R0          |
// | memory[1]   |                 | R1          |
// | memory[2]   |                 | R2          |
// | ...         |                 | R3          |
// | memory[...] |                 | R4          |
// | memory[65535]|                | R5          |
// +-------------+                 | R6          |
//                                 | R7          |
//                                 | PC          |
//                                 | COND        |
//                                 +-------------+
//  ^
//  |
//  instruction 16-bit
//  opcode ada di 4 bit paling kiri        

// memory[address] = instruction 16-bit
// instruction:
// +--------+------------------------+
// | opcode | sisa detail instruction |
// +--------+------------------------+
// | bit15-12 | bit11-0              |
// +--------+------------------------+

// memory = tempat penyimpanan utama
// register = tempat kerja kecil di CPU/VM
// Memory itu seperti gudang besar.
// Register itu seperti meja kerja kecil.
// Barang banyak disimpan di gudang.
// Tapi ketika mau diproses, barang diambil dulu ke meja kerja.
// ---------------------------------------------------------------------


// condition flags for the LC-3 instruction set architecture
// The LC-3 uses three condition flags to indicate the result of an operation:
// - Positive (P): Set when the result of an operation is positive.
// - Zero (Z): Set when the result of an operation is zero.
// - Negative (N): Set when the result of an operation is negative.
enum
{
    FL_POS = 1 << 0, /* P */
    FL_ZRO = 1 << 1, /* Z */
    FL_NEG = 1 << 2, /* N */
};

// The << symbol is called the left bitshift operator. (n << k) shifts the bits of n to the left k places. Thus 1 << 2 will equal 4
// For example, 
// - if n is 5 (which is 0000 0101 in binary) and k is 2,
// - then n << k will shift the bits of n to the left by 2 places, 
// - resulting in 0001 0100 in binary, which is equal to 20 in decimal.

// In this code, the left bitshift operator is used to define the condition flags for the LC-3 instruction set architecture. Each flag is represented as a bit in a 3-bit binary number, where the least significant bit (LSB) represents the positive flag, the middle bit represents the zero flag, and the most significant bit (MSB) represents the negative flag. By using the left bitshift operator, we can easily set or clear each flag by manipulating the corresponding bits in a single integer variable.

int main(void) {
    
    printf("Hello, C!\n");
    return 0;
}
