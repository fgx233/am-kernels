#include <am.h>
#include <klib.h>

extern Area heap;

char table[16] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F'};



void put_wait(char str, int *fifo) {
  if (*fifo >= 16) {
    while (1) {
      // volatile uint8_t lsr = *(uint8_t *)(0x10000005);
      uint8_t lsr = *(volatile const uint8_t *)0x10000005;
      if ((lsr >> 5) & 1) {
        *fifo = 0;
        break;
      }
    }
  }
  putch(str);
  *fifo = *fifo + 1;
}

void helper(uint32_t addr, int *fifo) {
  if (addr >= 16) {
    helper(addr / 16, fifo);
    put_wait(table[addr % 16], fifo);
  } else {
    put_wait(table[addr % 16], fifo);
  }
}

void printAddr(uint32_t addr, int *fifo) {
  helper(addr, fifo);
  put_wait('\n', fifo);
}


void printMsg(char *str, int *fifo) {
  char *p = str;
  while (*p != 0)
  {
    put_wait(*p, fifo);
    p++;
  }
}

int main() {
  // int fifo = 0;
  // for (uint32_t i = (uint32_t)heap.start; i < (uint32_t)heap.end; i ++) {
  //   *(volatile uint8_t *)i = (uint8_t)(i & 0xff);
  // }
  // for (uint32_t i = (uint32_t)heap.start; i < (uint32_t)heap.end; i ++) {
  //   if (*(volatile uint8_t *)i != (uint8_t)(i & 0xff)) {
  //     halt(1);
  //   }
  // }

  // for (uint32_t i = (uint32_t)heap.start; i < (uint32_t)heap.end; i += 2) {
  //   *(volatile uint16_t *)i = (uint16_t)(i & 0xffff);
  // }
  // for (uint32_t i = (uint32_t)heap.start; i < (uint32_t)heap.end; i += 2) {
  //   if (*(volatile uint16_t *)i != (uint16_t)(i & 0xffff)) {
  //     halt(1);
  //   }
  // }

  // for (uint32_t i = (uint32_t)heap.start; i < (uint32_t)heap.end; i += 4) {
  //   *(volatile uint32_t *)i = (uint32_t)(i & 0xffffffff);
  // }
  // for (uint32_t i = (uint32_t)heap.start; i < (uint32_t)heap.end; i += 4) {
  //   if (*(volatile uint32_t *)i != (uint32_t)(i & 0xffffffff)) {
  //     halt(1);
  //   }
  // }

  // for (uint32_t i = (uint32_t)heap.start; i < (uint32_t)heap.end; i ++) {
  //   *(volatile uint8_t *)i = (uint8_t)(i & 0xff);
  // }
  // for (uint32_t i = (uint32_t)heap.start; i < (uint32_t)heap.end; i ++) {
  //   if (*(volatile uint8_t *)i != (uint8_t)(i & 0xff)) {
  //     halt(1);
  //   }
  // }

  // for (uint32_t i = (uint32_t)heap.start; i < (uint32_t)heap.end; i += 2) {
  //   *(volatile uint16_t *)i = (uint16_t)(i & 0xffff);
  // }
  // for (uint32_t i = (uint32_t)heap.start; i < (uint32_t)heap.end; i += 2) {
  //   if (*(volatile uint16_t *)i != (uint16_t)(i & 0xffff)) {
  //     halt(1);
  //   }
  // }

  // for (uint32_t i = (uint32_t)heap.start; i < (uint32_t)heap.end; i += 4) {
  //   *(volatile uint32_t *)i = (uint32_t)(i & 0xffffffff);
  // }
  // for (uint32_t i = (uint32_t)heap.start; i < (uint32_t)heap.end; i += 4) {
  //   if (*(volatile uint32_t *)i != (uint32_t)(i & 0xffffffff)) {
  //     halt(1);
  //   }
  // }

  return 0;
}