#include "vector_macros.h"


#define MAC_ROW 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16
#define REP16(x) x,x,x,x,x,x,x,x,x,x,x,x,x,x,x,x
#define SHIFT_ROW(s) \
    s, s+1, s, s+2, \
    s, s+1, s, s+2, \
    s, s+1, s, s+2, \
    s, s+1, s, s+2


void TEST_CASE1(void) {
    VSET(4, e32, m1);
    VLOAD_32(v0, 0xAAAAAAAA, 0xAAAAAAAA,
                 0xAAAAAAAA, 0xAAAAAAAA);

    VSET(128, e32, m8);

    VLOAD_32(v8,
        MAC_ROW, MAC_ROW, MAC_ROW, MAC_ROW,
        MAC_ROW, MAC_ROW, MAC_ROW, MAC_ROW);

    VLOAD_32(v16,
        REP16(1),  REP16(2),  REP16(4),  REP16(8),
        REP16(16), REP16(32), REP16(64), REP16(128));

    VCLEAR(v24);

    // Set mask-undisturbed policy
    __asm__ volatile("vsetvli zero, %0, e32, m8, ta, mu"
                     :: "r"(128));

    // Set accsft and MULSFT to zero
    __asm__ volatile("csrw vcsr, zero");
    __asm__ volatile("vdsmacini.i 0");

    // First accumulation
    __asm__ volatile("vdsmac.vv v8, v16, v0.t");

    // Final accumulation and writeback
    __asm__ volatile("vdsmaco.vv v24, v8, v16, v0.t");

    // Only one destination vector register
    VSET(16, e32, m1);

    VCMP_U32(1, v24,
        0, 1020, 0, 2040,
        0, 3060, 0, 4080,
        0, 5100, 0, 6120,
        0, 7140, 0, 8160);
}


void TEST_CASE2(void) {
    VSET(128, e32, m8);

    uint32_t cfg = (13u << 3);
    __asm__ volatile("csrw vcsr, %0" :: "r"(cfg));

    VLOAD_32(v8,
        MAC_ROW, MAC_ROW, MAC_ROW, MAC_ROW,
        MAC_ROW, MAC_ROW, MAC_ROW, MAC_ROW);

    VLOAD_32(v16,
        REP16(1),  REP16(2),  REP16(4),  REP16(8),
        REP16(16), REP16(32), REP16(64), REP16(128));

    VLOAD_32(v24,
        SHIFT_ROW(0), SHIFT_ROW(1),
        SHIFT_ROW(2), SHIFT_ROW(3),
        SHIFT_ROW(4), SHIFT_ROW(5),
        SHIFT_ROW(6), SHIFT_ROW(7));

    __asm__ volatile("vdsmacini.v v24");

    __asm__ volatile("vdsmac.vv v8, v16");
    __asm__ volatile("vdsmaco.vv v24, v8, v16");

    VSET(16, e32, m1);

    VCMP_I32(2, v24,
        16, 16, 48, 16,
        80, 48, 112, 32,
        144, 80, 176, 48,
        208, 112, 240, 64);
}

void TEST_CASE3(void) {
    VSET(128, e32, m8);

    uint32_t cfg = (13u << 3);
    __asm__ volatile("csrw vcsr, %0" :: "r"(cfg));

    VLOAD_32(v8,
        MAC_ROW, MAC_ROW, MAC_ROW, MAC_ROW,
        MAC_ROW, MAC_ROW, MAC_ROW, MAC_ROW);

    VLOAD_32(v16,
        REP16(2),  REP16(4),  REP16(6),  REP16(8),
        REP16(10), REP16(12), REP16(14), REP16(16));

    VLOAD_32(v24,
        REP16(0), REP16(1), REP16(0), REP16(1),
        REP16(0), REP16(1), REP16(0), REP16(1));

    __asm__ volatile("vdsmacini.v v24");

    // Broadcast v16[0] = 2
    __asm__ volatile("vdsmac.vs v8, v16");

    // Element-wise multiplication
    __asm__ volatile("vdsmac.vv v8, v16");

    // Broadcast v8[0] = 1
    __asm__ volatile("vdsmaco.vs v24, v16, v8");

    VSET(16, e32, m1);

    VCMP_I32(3, v24,
        116, 180, 244, 308,
        372, 436, 500, 564,
        628, 692, 756, 820,
        884, 948, 1012, 1076);
}

void TEST_CASE4(void) {
    VSET(128, e32, m8);

    uint32_t cfg = (13u << 3) | (2u << 8);
    __asm__ volatile("csrw vcsr, %0" :: "r"(cfg));

    VLOAD_32(v8,
        MAC_ROW, MAC_ROW, MAC_ROW, MAC_ROW,
        MAC_ROW, MAC_ROW, MAC_ROW, MAC_ROW);

    VLOAD_32(v16,
        REP16(2),  REP16(4),  REP16(6),  REP16(8),
        REP16(10), REP16(12), REP16(14), REP16(16));

    VLOAD_32(v24,
        REP16(0), REP16(1), REP16(0), REP16(1),
        REP16(0), REP16(1), REP16(0), REP16(1));

    __asm__ volatile("vdsmacini.v v24");

    __asm__ volatile("vdsmac.vs v8, v16");
    __asm__ volatile("vdsmac.vv v8, v16");
    __asm__ volatile("vdsmaco.vs v24, v16, v8");

    VSET(16, e32, m1);

    VCMP_I32(4, v24,
         29,  45,  61,  77,
         93, 109, 125, 141,
        157, 173, 189, 205,
        221, 237, 253, 269);
}

void TEST_CASE5(void) {
    VSET(4, e32, m1);

    VLOAD_32(v0,
        0xAAAA5555,
        0xCCCC3333,
        0xF0F00F0F,
        0xFF0000FF);

    VSET(128, e32, m8);

    __asm__ volatile("csrw vcsr, zero");

    VLOAD_32(v8,
        REP16(1), REP16(1), REP16(1), REP16(1),
        REP16(1), REP16(1), REP16(1), REP16(1));

    VLOAD_32(v16,
        REP16(1),  REP16(2),  REP16(4),  REP16(8),
        REP16(16), REP16(32), REP16(64), REP16(128));

    __asm__ volatile("vdsmacini.i 0");

    // Different masks across overlapping registers
    __asm__ volatile("vdsmac.vv v8, v16, v0.t");

    // Unmasked final accumulation, scalar = 1
    __asm__ volatile("vdsmaco.vs v24, v8, v16");

    VSET(16, e32, m1);

    VCMP_I32(5, v24,
         93,  94,  97,  98,
        109, 110, 113, 114,
        157, 158, 161, 162,
        173, 174, 177, 178);
}

void TEST_CASE6(void) {
    VSET(20, e32, m2);

    uint32_t cfg = (13u << 3);
    __asm__ volatile("csrw vcsr, %0" :: "r"(cfg));

    VLOAD_32(v8,
         1,  2,  3,  4,  5,  6,  7,  8,
         9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20);

    VLOAD_32(v16,
        REP16(2),
        6, 6, 6, 6);

    VCLEAR(v24);

    __asm__ volatile("vdsmacini.i 0");

    __asm__ volatile("vdsmac.vv v8, v16");
    __asm__ volatile("vdsmaco.vs v24, v8, v16");

    VSET(16, e32, m1);

    VCMP_I32(6, v24,
        140, 152, 164, 176,
         20,  24,  28,  32,
         36,  40,  44,  48,
         52,  56,  60,  64);
}

#undef SHIFT_ROW

#undef MAC_ROW
#undef REP16

int main(void) {
  INIT_CHECK();
  enable_vec();

  TEST_CASE1();
  TEST_CASE2();
  TEST_CASE3();
  TEST_CASE4();
  TEST_CASE5();
  TEST_CASE6();

  EXIT_CHECK();
}