#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

enum {
    OP_LDI = 0x10,
    OP_ADDI = 0x20,
    OP_HALT = 0xFF
};

typedef struct Cpu {
    uint8_t a;
    size_t pc;
    bool carry;
    bool zero;
    bool halted;
} Cpu;

typedef enum {
    STEP_OK,
    STEP_HALTED,
    STEP_END,
    STEP_MISSING_OPERAND,
    STEP_BAD_OPCODE
} StepStatus;

static StepStatus cpu_step(Cpu *cpu, const uint8_t *program, size_t length) {
    if (cpu->halted) {
        return STEP_HALTED;
    }

    if (cpu->pc >= length) {
        return STEP_END;
    }

    Cpu next = *cpu;
    const uint8_t opcode = program[next.pc];
    next.pc++;

    switch (opcode) {
        case OP_LDI:
        case OP_ADDI: {
            if (next.pc >= length) {
                return STEP_MISSING_OPERAND;
            }

            const uint8_t operand = program[next.pc];
            next.pc++;
            
            if (opcode == OP_LDI) {
                next.a = operand;
                next.carry = false;
            } else {
                const unsigned sum = (unsigned)next.a + (unsigned)operand;
                next.carry = (sum > UINT8_MAX);
                next.a = (uint8_t)sum;
            }

            next.zero = (next.a == 0);
            break;
        }
        case OP_HALT:
            next.halted = true;
            break;

        default:
            return STEP_BAD_OPCODE;
    }

    *cpu = next;
    return next.halted ? STEP_HALTED : STEP_OK;
}

static const char *status_name(StepStatus s) {
    switch(s) {
        case STEP_OK:
            return "OK";
        case STEP_HALTED:
            return "HALTED";
        case STEP_END:
            return "END";
        case STEP_MISSING_OPERAND:
            return "MISSING_OPERAND";
        case STEP_BAD_OPCODE:
            return "BAD_OPCODE";
        default:
            return "INVALID_STATUS";
    }
}

static StepStatus trace_step(Cpu *cpu, const uint8_t *program, size_t length) {
    const size_t start = cpu->pc;
    const StepStatus s = cpu_step(cpu, program, length);

    printf("PC = %u -> %u | A = %u C = %d Z = %d H = %d | %s\n",
            (unsigned)start, (unsigned)cpu->pc, (unsigned)cpu->a,
            cpu->carry, cpu->zero, cpu->halted, status_name(s));

    return s;
}

int main(void) {

    const uint8_t program[] = {OP_HALT};
    const size_t length = sizeof(program);
    Cpu cpu = {.zero = true};

    for (;;) {
        const StepStatus s = trace_step(&cpu, program, length);

        if (s == STEP_OK) {
            continue;
        }
        if (s == STEP_HALTED) {
            return 0;
        }
        return 1;
    }
}