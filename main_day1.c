#include <stdio.h>
#include <stdint.h>

enum {
    OP_LDI = 0x10,
    OP_ADDI = 0x20,
    OP_HALT = 0xFF
};

int main(void) {
    const uint8_t program[] = {OP_LDI, 0xFA, OP_ADDI, 0x0A, OP_HALT};
    const size_t length = sizeof(program);

    size_t pc = 0; // PC - Program Counter
    uint8_t a = 0;

    while (pc < length) {
        const size_t start = pc;
        const uint8_t opcode = program[pc];
        pc++;

        switch (opcode) {
            case OP_LDI:
            case OP_ADDI: {
                if (pc >= length) {
                    fprintf(stderr, "Error at %zu | missing operand\n", start);
                    return 1;
                }

                const uint8_t operand = program[pc];
                pc++;

                if (opcode == OP_LDI) {
                    a = operand;
                    printf("%zu | LDI %u | A = %u | next = %zu\n",
                            start, (unsigned)operand, (unsigned)a, pc);
                } else {
                    const unsigned sum = (unsigned)a + (unsigned)operand;
                    a = (uint8_t)sum;
                    printf("%zu | ADDI %u | Sum = %u | A = %u | next = %zu\n",
                            start, (unsigned)operand, sum, (unsigned)a, pc);
                }
                break;
            }
            case OP_HALT: {
                printf("%zu | HALT | A = %u | next = %zu\n",
                        start, (unsigned)a, pc);
                return 0;
            }
            default: {
                fprintf(stderr, "Error at %zu | unknown opcode %02X\n",
                        start, (unsigned)opcode);
                return 1;
            }
        }
    }
    
    return 0;
}