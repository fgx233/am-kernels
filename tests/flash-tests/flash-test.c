#include <am.h>
#include <klib.h>
#include <klib-macros.h>

Area flash_area = RANGE(0x30000000, 0x31000000);

int main() {
  for (uint32_t addr = (uint32_t)flash_area.start; addr < 0x3000ffff; addr ++) {
    if (*(uint8_t *)addr != (addr & 0xff)) {
      halt(1);
    }
  }
  return 0;
}