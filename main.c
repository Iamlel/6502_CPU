#include <stdio.h>

#define program "CPU"

typedef unsigned char byte;
typedef unsigned short word;

// TODO : name the pages.
// | Page | Name         | Start  | End    |
// |  00  | Zero         | 0x0000 | 0x00FF |
// |  01  | ____________ | 0x0100 | 0x01FF |
// |  02  | ____________ | 0x0200 | 0x02FF |
// |  03  | Stack        | 0x0300 | 0x03FF |

#define MEMORY 256 * 256
typedef struct memory {
    byte data[MEMORY];
} memory;

void RESET_MEM(memory *mem) {
    for (word i = 0;      i < 0x0100; i++) { mem->data[i] = 0; }
    for (int i = 0x0100; i < MEMORY; i++) { mem->data[i] = 0; }
}

// TODO : change status flags to match what you want.

typedef struct lel_cpu {
    // 8-bit accumulator
    byte A;

    // 8-bit data registers
    byte X, Y;

    // status flag bits
    union {
        struct status_flags { 
            byte C        : 1; // carry
            byte Z        : 1; // zero
            byte I        : 1; // interupt disable
            byte D        : 1; // decimal
            byte B        : 1; // break
            byte reserved : 1; // reserved
            byte V        : 1; // overflow
            byte N        : 1; // negative
        } F;
        byte AF;
    };

    // 8-bit stack pointer
    byte SP;

    // 16-bit program counter
    union {
        word PC;
        struct {
            byte LPC;
            byte RPC;
        };
    };
} lel_cpu;

void RESET(lel_cpu *cpu, memory *mem) {
    cpu->PC = 0x0100;

    cpu->A = 0;

    cpu->X = 0;
    cpu->Y = 0;

    cpu->AF = 0;
    cpu->F.N = 1;

    cpu->SP = 0;

    RESET_MEM(mem);
}

//void EXECUTE(cpu *cpu) {
//}

int main() {
    lel_cpu cpu;
    memory mem;

    RESET(&cpu, &mem);

    //mem.data[0] = 1;
    //printf("%d\n", mem.data[0]);
    //init(&mem);
    //printf("%d\n", mem.data[0]);

    //cpu test;
    //test.PC = 0xABCD;
    //printf("%d\n", test.PC);
    //printf("%d\n", test.RPC);
    //printf("%d\n\n", test.LPC);
    //test.LPC = 0x0;
    //printf("%d\n", test.PC);
    //printf("%d\n", test.RPC);
    //printf("%d\n", test.LPC);
    return 0;
}
