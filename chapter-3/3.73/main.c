#include <stdio.h>
#include <stdint.h>
#include <limits.h>

typedef enum {UNKNOWN, NEG, ZERO, POS} range_t;

range_t find_range(float x);

__asm__(
".globl find_range                                        \n"
"find_range:                                              \n"
"    movl $0, %eax               # UNKNOWN                \n"
"    movl $1, %edx               # NEG                    \n"
"    movl $2, %ecx               # ZERO                   \n"
"    movl $3, %esi               # POS                    \n"

"    vxorps %xmm1, %xmm1, %xmm1 # xmm1 = 0.0              \n"
"    ucomiss %xmm0, %xmm1       # compare 0 vs x          \n"

"    cmovl %edx, %eax            # NEG                    \n"
"    cmove %ecx, %eax            # ZERO                   \n"
"    cmova %esi, %eax            # POS                    \n"

"    ret                         \n"
);

const char *names[] = {"UNKNOWN", "NEG", "ZERO", "POS"};

// Reference C version
range_t find_range_c(float x)
{
    if (x < 0) return NEG;
    else if (x == 0) return ZERO;
    else if (x > 0) return POS;
    else return UNKNOWN;
}

int main(void) {
    union {
        uint32_t u;
        float f;
    } conv;

    unsigned long mismatches = 0;

    for (conv.u = 0; conv.u < UINT_MAX; conv.u++) {
        range_t r_asm = find_range(conv.f);
        range_t r_c   = find_range_c(conv.f);

        if (r_asm != r_c) {
            if (mismatches++ < 10)
                printf("Mismatch at 0x%08x: asm=%s c=%s\n", conv.u, names[r_asm], names[r_c]);
        }
    }

    printf("Done. Total mismatches: %lu\n", mismatches);

    return 0;
}

