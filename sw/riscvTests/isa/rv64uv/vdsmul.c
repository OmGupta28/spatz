// This file tests vdsmul.vv and vdsmul.vs

#include "vector_macros.h"

void TEST_CASE1(){
    VSET(4, e32, m1);
    uint32_t SET_MULFST = 0; //no shifting
    __asm__ volatile("csrrw x0, vcsr, %0" :: "r"(SET_MULFST));
    VLOAD_32(v4, 0x00000001, 0x00000003, 0x00000004, 0x00000002);
    VLOAD_32(v8, 0x0000FFFF, 0xFFFFFFFE, 0x11111111, 0xABCD9999);
    __asm__ volatile("vdsmul.vs v12, v8, v4");
    VCMP_U32(1, v12, 0x0000FFFF, 0xFFFFFFFE, 0x11111111, 0xABCD9999);

    VCLEAR(v12);
    VLOAD_32(v4, 0x00000001, 0x00000002, 0x00000003, 0x00000002);
    VLOAD_32(v8, 0x00000001, 0x00000002, 0x00000003, 0x00000001);
    __asm__ volatile("vdsmul.vv v12, v8, v4");
    VCMP_U32(2, v12, 0x00000001, 0x00000004, 0x00000009, 0x00000002);
}

void TEST_CASE2(){
    VCLEAR(v12);
    VSET(4, e32, m1);
    uint32_t SET_MULFST = 0; //no shifting
    __asm__ volatile("csrrw x0, vcsr, %0" :: "r"(SET_MULFST));
    VLOAD_32(v4, 0x00000002, 0x00000003, 0x00000004, 0x00000002);
    VLOAD_32(v8, 0x0000FFFF, 0xFFFFFFFE, 0x11111111, 0xEFFFFFFF);
    __asm__ volatile("vdsmul.vs v12, v8, v4");
    VCMP_U32(3, v12, 0x0001FFFE, 0xFFFFFFFC, 0x22222222, 0xDFFFFFFE);
}

void TEST_CASE3() {
    VSET(4, e32, m1);

    uint32_t config = 0; // mulsft = 0
    __asm__ volatile("csrw vcsr, %0" :: "r"(config));

    VLOAD_32(v4, 2, 0, 0, 0);
    VLOAD_32(v8, 0x40000000, 0xBFFFFFFF, 0x3FFFFFFF, 0xC0000000);  // all should saturate

    __asm__ volatile("vdsmul.vs v12, v8, v4");

    VCMP_U32(4, v12, 0x7FFFFFFF, 0x80000000, 0x7FFFFFFE, 0x80000000); 

    __asm__ volatile("vdsmul.vv v12, v8, v4");

    VCMP_U32(5, v12, 0x7FFFFFFF, 0, 0, 0);     
}

void TEST_CASE4() {
    VSET(4, e32, m1);

    uint32_t config = 1u << 3;
    __asm__ volatile("csrw vcsr, %0" :: "r"(config));

    VLOAD_32(v4, 2, 0, 0, 0);
    VLOAD_32(v8, 0x40000000, 0xBFFFFFFF, 0x7FFFFFFF, 0x80000000);

    __asm__ volatile("vdsmul.vs v12, v8, v4");

    VCMP_U32(6, v12, 0x40000000, 0xBFFFFFFF, 0x7FFFFFFF, 0x80000000);
}

void TEST_CASE5() {
    VSET(4, e32, m2);

    uint32_t config = 1u << 3;
    __asm__ volatile("csrw vcsr, %0" :: "r"(config));

    VLOAD_32(v4, 2, 1, 1, 1);
    VLOAD_32(v8, 0x50000000, 0xBFFFFFFF, 0x7FFFFFFF, 0x80000000); // shift by 1 so same answer

    __asm__ volatile("vdsmul.vs v12, v8, v4");

    VCMP_U32(7, v12, 0x50000000, 0xBFFFFFFF, 0x7FFFFFFF, 0x80000000);
}

void TEST_CASE6() {
    VSET(4, e32, m1);

    uint32_t config = 0;
    __asm__ volatile("csrw vcsr, %0" :: "r"(config));

    VLOAD_32(v4, 0xFFFFFFFF, 1, 2, 7);
    VLOAD_32(v8, 0x80000000, 0x80000000,
                 0x40000000, 0xFFFFFFFD);

    __asm__ volatile("vdsmul.vv v12, v8, v4");

    VCMP_U32(8, v12,
             0x7FFFFFFF,  
             0x80000000,  
             0x7FFFFFFF,  
             0xFFFFFFEB); 
}

void TEST_CASE7() {
    VSET(32, e32, m2);

    uint32_t config = 0;
    __asm__ volatile("csrw vcsr, %0" :: "r"(config));

    // Only v4[0] should be used
    VLOAD_32(v4, 2, 99, 77, 55);

    VLOAD_32(v8,
        1, -1, 2, -2, 3, -3, 4, -4,
        5, -5, 6, -6, 7, -7, 8, -8,
        9, -9, 10, -10, 11, -11, 12, -12,
        13, -13, 14, -14, 15, -15, 16, -16);

    __asm__ volatile("vdsmul.vs v12, v8, v4");

    VCMP_U32(9, v12,
        2, -2, 4, -4, 6, -6, 8, -8,
        10, -10, 12, -12, 14, -14, 16, -16,
        18, -18, 20, -20, 22, -22, 24, -24,
        26, -26, 28, -28, 30, -30, 32, -32);
}

int main(void) {
  INIT_CHECK();
  enable_vec();

  TEST_CASE1();
  TEST_CASE2();
  TEST_CASE3();
  TEST_CASE4();
  TEST_CASE5();
  TEST_CASE6();
  TEST_CASE7();


  EXIT_CHECK();
}