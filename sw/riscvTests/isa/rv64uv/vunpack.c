// tests Zvw's unpack imaginary and real instructions
// When SEW is 32bit, the 16bit real part of the SC16 complex number is converted into 32bit output.
// When SEW is 32bit, the 16bit imaginary part of the SC16 complex number is converted into 32bit
// output.

#include "vector_macros.h"

void TEST_CASE1(){
  // 4 elements without mask  
  VSET(4, e32, m1);

  VLOAD_32(v2, 0xFFFF0001, 0xABCD1111, 0xAAAA9999, 0XFFFC9191);

  // extract the imaginary part
  asm volatile("vcunpacki.v v4, v2");
  VCMP_U32(1, v4, 0xFFFF0000, 0xABCD0000, 0xAAAA0000, 0xFFFC0000);

  // extract the real part
  asm volatile("vcunpackr.v v5, v2");
  VCMP_U32(2, v5, 0x00010000, 0x11110000, 0x99990000, 0x91910000);
}

void TEST_CASE2(){
  // 4 elements with 1100 mask  
  VSET(4, e32, m1);

  VLOAD_32(v2, 0xFFFF0001, 0xABCD1111, 0xAAAA9999, 0XFFFC9191);
  VLOAD_32(v0, 0xC);
  VCLEAR(v4);
  VCLEAR(v5);

  // extract the imaginary part
  asm volatile("vcunpacki.v v4, v2, v0.t");
  VCMP_U32(1, v4, 0x00000000, 0x00000000, 0xAAAA0000, 0xFFFC0000);

  // extract the real part
  asm volatile("vcunpackr.v v5, v2, v0.t");
  VCMP_U32(2, v5, 0x00000000, 0x00000000, 0x99990000, 0x91910000);
}

void TEST_CASE3(){
  // 8 elements with 11110000 mask  
  VSET(8, e32, m1);

  VLOAD_32(v2, 0xFFFF0001, 0xABCD1111, 0xAAAA9999, 0XFFFC9191, 0xDDDD0011, 0xCCCC2222, 0xA1A10022, 0xFCFC2020);
  VLOAD_32(v0, 0xF0);
  VCLEAR(v4);
  VCLEAR(v5);

  // extract the imaginary part
  asm volatile("vcunpacki.v v4, v2, v0.t");
  VCMP_U32(1, v4, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xDDDD0000, 0xCCCC0000, 0xA1A10000, 0xFCFC0000);

  // extract the real part
  asm volatile("vcunpackr.v v5, v2, v0.t");
  VCMP_U32(2, v5, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00110000, 0x22220000, 0x00220000, 0x20200000);
}

void TEST_CASE4(){
  // 8 elements with no mask  
  VSET(8, e32, m1);

  VLOAD_32(v2, 0xFFFF0001, 0xABCD1111, 0xAAAA9999, 0XFFFC9191, 0xDDDD0011, 0xCCCC2222, 0xA1A10022, 0xFCFC2020);
  VCLEAR(v4);
  VCLEAR(v5);

  // extract the imaginary part
  asm volatile("vcunpacki.v v4, v2");
  VCMP_U32(1, v4, 0xFFFF0000, 0xABCD0000, 0xAAAA0000, 0xFFFC0000, 0xDDDD0000, 0xCCCC0000, 0xA1A10000, 0xFCFC0000);

  // extract the real part
  asm volatile("vcunpackr.v v5, v2");
  VCMP_U32(2, v5, 0x00010000, 0x11110000, 0x99990000, 0x91910000, 0x00110000, 0x22220000, 0x00220000, 0x20200000);
}

void TEST_CASE5(){
  // 8 elements with no mask and LMUL = 2
  VSET(8, e32, m2);

  VLOAD_32(v2, 0xFFFF0001, 0xABCD1111, 0xAAAA9999, 0XFFFC9191, 0xDDDD0011, 0xCCCC2222, 0xA1A10022, 0xFCFC2020);
  VCLEAR(v4);
  VCLEAR(v6);

  // extract the imaginary part
  asm volatile("vcunpacki.v v4, v2");
  VCMP_U32(1, v4, 0xFFFF0000, 0xABCD0000, 0xAAAA0000, 0xFFFC0000, 0xDDDD0000, 0xCCCC0000, 0xA1A10000, 0xFCFC0000);

  // extract the real part
  asm volatile("vcunpackr.v v6, v2");
  VCMP_U32(2, v6, 0x00010000, 0x11110000, 0x99990000, 0x91910000, 0x00110000, 0x22220000, 0x00220000, 0x20200000);
}

void TEST_CASE6(){
  // 8 elements with no mask and LMUL = 4
  VSET(8, e32, m4);

  VLOAD_32(v4, 0xFFFF0001, 0xABCD1111, 0xAAAA9999, 0XFFFC9191, 0xDDDD0011, 0xCCCC2222, 0xA1A10022, 0xFCFC2020);
  VCLEAR(v8);
  VCLEAR(v12);

  // extract the imaginary part
  asm volatile("vcunpacki.v v8, v4");
  VCMP_U32(1, v8, 0xFFFF0000, 0xABCD0000, 0xAAAA0000, 0xFFFC0000, 0xDDDD0000, 0xCCCC0000, 0xA1A10000, 0xFCFC0000);

  // extract the real part
  asm volatile("vcunpackr.v v12, v4");
  VCMP_U32(2, v12, 0x00010000, 0x11110000, 0x99990000, 0x91910000, 0x00110000, 0x22220000, 0x00220000, 0x20200000);
}

void TEST_CASE7(){
  // 8 elements with no mask and LMUL = 8
  VSET(8, e32, m8);

  VLOAD_32(v8, 0xFFFF0001, 0xABCD1111, 0xAAAA9999, 0XFFFC9191, 0xDDDD0011, 0xCCCC2222, 0xA1A10022, 0xFCFC2020);
  VCLEAR(v16);
  VCLEAR(v24);

  // extract the imaginary part
  asm volatile("vcunpacki.v v16, v8");
  VCMP_U32(1, v16, 0xFFFF0000, 0xABCD0000, 0xAAAA0000, 0xFFFC0000, 0xDDDD0000, 0xCCCC0000, 0xA1A10000, 0xFCFC0000);

  // extract the real part
  asm volatile("vcunpackr.v v24, v8");
  VCMP_U32(2, v24, 0x00010000, 0x11110000, 0x99990000, 0x91910000, 0x00110000, 0x22220000, 0x00220000, 0x20200000);
}

void TEST_CASE8() {
  VSET(16, e32, m8);

  VLOAD_32(v8,
      0x00010002, 0x00030004, 0xFFFF0005, 0x0006FFFF,
      0x80007FFF, 0x7FFF8000, 0x1234ABCD, 0xABCD1234,
      0x00000000, 0xFFFFFFFF, 0xAAAA5555, 0x5555AAAA,
      0x00110022, 0xFFFEFFFD, 0x4000C000, 0xC0004000);

  asm volatile("vcunpacki.v v16, v8");

  VCMP_U32(1, v16,
      0x00010000, 0x00030000, 0xFFFF0000, 0x00060000,
      0x80000000, 0x7FFF0000, 0x12340000, 0xABCD0000,
      0x00000000, 0xFFFF0000, 0xAAAA0000, 0x55550000,
      0x00110000, 0xFFFE0000, 0x40000000, 0xC0000000);

  asm volatile("vcunpackr.v v24, v8");

  VCMP_U32(2, v24,
      0x00020000, 0x00040000, 0x00050000, 0xFFFF0000,
      0x7FFF0000, 0x80000000, 0xABCD0000, 0x12340000,
      0x00000000, 0xFFFF0000, 0x55550000, 0xAAAA0000,
      0x00220000, 0xFFFD0000, 0xC0000000, 0x40000000);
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
  TEST_CASE8();

  EXIT_CHECK();
}