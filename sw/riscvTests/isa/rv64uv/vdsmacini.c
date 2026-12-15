#include "vector_macros.h"

void TEST_CASE1(void){
    VSET(4, e32, m1);
    VLOAD_32(v1, 3, 2, 4, 1);
    VLOAD_32(v2, 3, 2, 4, 1);
    VLOAD_32(v3, 3, 2, 4, 1);
    __asm__ volatile("vdsmacini.v v1");
    __asm__ volatile("vadd.vv v4, v2, v3");
    VCMP_U32(1, v4, 6, 4, 8, 2);
}

// void TEST_CASE2(void) {
//     VSET(128, e32, m8);

//     // Source group: v8–v15
//     VLOAD_32(v8,
//         // v8
//          0,  1,  2,  3,  4,  5,  6,  7,
//          8,  9, 10, 11, 12, 13, 14, 15,
//         // v9
//         16, 17, 18, 19, 20, 21, 22, 23,
//         24, 25, 26, 27, 28, 29, 30, 31,
//         // v10
//          3,  4,  5,  6,  7,  8,  9, 10,
//         11, 12, 13, 14, 15, 16, 17, 18,
//         // v11
//         19, 20, 21, 22, 23, 24, 25, 26,
//         27, 28, 29, 30, 31,  0,  1,  2,
//         // v12
//          6,  7,  8,  9, 10, 11, 12, 13,
//         14, 15, 16, 17, 18, 19, 20, 21,
//         // v13
//         22, 23, 24, 25, 26, 27, 28, 29,
//         30, 31,  0,  1,  2,  3,  4,  5,
//         // v14
//          9, 10, 11, 12, 13, 14, 15, 16,
//         17, 18, 19, 20, 21, 22, 23, 24,
//         // v15
//         25, 26, 27, 28, 29, 30, 31,  0,
//          1,  2,  3,  4,  5,  6,  7,  8);

//     __asm__ volatile("vdsmacini.v v8");
// }

// void TEST_CASE3(void){
//     VSET(4, e32, m1);
//     VLOAD_32(v1, 3, 2, 4, 1);
//     VLOAD_32(v0, 0xAAAAAAAA);
//     __asm__ volatile("vdsmacini.v v1, v0.t");
// }

// void TEST_CASE4(void){
//     VSET(4, e32, m1);
//     VLOAD_32(v0, 0xAAAAAAAA);
//     __asm__ volatile("vdsmacini.i 5, v0.t");
// }

// void TEST_CASE5(void){
//     VSET(4, e32, m1);
//     __asm__ volatile("vdsmacini.i 5");
// }

// void TEST_CASE6(void){
//     uint32_t scalar = 7;
//     VSET(4, e32, m1);
//     VLOAD_32(v0, 0xAAAAAAAA);
//     __asm__ volatile("vdsmacini.s %0, v0.t" :: "r"(scalar));
// }

// void TEST_CASE7(void){
//     uint32_t scalar = 7;
//     VSET(4, e32, m1);
//     __asm__ volatile("vdsmacini.s %0" :: "r"(scalar));
// }

int main(void) {
  INIT_CHECK();
  enable_vec();

  TEST_CASE1();
//   TEST_CASE2();
//   TEST_CASE3();
//   TEST_CASE4();
//   TEST_CASE5();
//   TEST_CASE6();
//   TEST_CASE7();

  EXIT_CHECK();
}