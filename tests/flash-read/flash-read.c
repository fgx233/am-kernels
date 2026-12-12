#include <am.h>

#define SPI_BASE  0x10001000
#define SPI_RX0   (*(volatile uint32_t *)(SPI_BASE + 0x00))
#define SPI_RX1   (*(volatile uint32_t *)(SPI_BASE + 0x04))
#define SPI_RX2   (*(volatile uint32_t *)(SPI_BASE + 0x08))
#define SPI_RX3   (*(volatile uint32_t *)(SPI_BASE + 0x0C))
#define SPI_TX0   (*(volatile uint32_t *)(SPI_BASE + 0x00))
#define SPI_TX1   (*(volatile uint32_t *)(SPI_BASE + 0x04))
#define SPI_TX2   (*(volatile uint32_t *)(SPI_BASE + 0x08))
#define SPI_TX3   (*(volatile uint32_t *)(SPI_BASE + 0x0C))
#define SPI_CTRL  (*(volatile uint32_t *)(SPI_BASE + 0x10))
#define SPI_DIV   (*(volatile uint32_t *)(SPI_BASE + 0x14))
#define SPI_SS    (*(volatile uint32_t *)(SPI_BASE + 0x18))

#define FLASH_BASE 0x30000000
#define FLASH_END  0x31000000

uint32_t flash_read(uint32_t addr) {
  // 将需要发送给flash颗粒的命令设置到SPI master的TX寄存器中
  SPI_TX1 = (0x03 << 24) | (addr & 0xffffff);

  // 设置除数寄存器
  SPI_DIV = 0;

  // 设置控制寄存器（长度，收发数据采样边沿，自动片选）
  SPI_CTRL = 0x40 | 1 << 10 | 1 << 13;
  
  // 设置SS寄存器，选择flash颗粒作为slave，其slave编号为0
  SPI_SS = 0b1;

  // 启动传输
  SPI_CTRL = SPI_CTRL | 1 << 8;

  // 轮询控制寄存器完成标志
  while (1) {
    if (((SPI_CTRL >> 8) & 1) == 0) {
      break;
    }
  }

  uint32_t read_data = SPI_RX0;
  uint32_t byte3 = read_data & 0xff;
  uint32_t byte2 = (read_data >> 8) & 0xff;
  uint32_t byte1 = (read_data >> 16) & 0xff;
  uint32_t byte0 = (read_data >> 24) & 0xff;

  return byte3 << 24 | byte2 << 16 | byte1 << 8 | byte0;
}

uint8_t bitrev(uint8_t data) {
  // 将需要发送给flash颗粒的命令设置到SPI master的TX寄存器中
  SPI_TX0 = data << 8;

  // 设置除数寄存器
  SPI_DIV = 0;

  // 设置控制寄存器（长度，收发数据采样边沿,自动片选）
  SPI_CTRL = 0x10 | 1 << 10 | 1 << 13;

  // 设置SS寄存器，选择bitrev颗粒作为slave，其slave编号为7
  SPI_SS = 0b10000000;

  // 启动传输
  SPI_CTRL = SPI_CTRL | 1 << 8;

  // 轮询控制寄存器完成标志
  while (1) {
    if (((SPI_CTRL >> 8) & 1) == 0) {
      break;
    }
  }

  return (uint8_t)SPI_RX0;
}

uint8_t flipped(uint8_t test) {
  uint8_t bit0 = (test >> 7) & 1;
  uint8_t bit1 = (test >> 6) & 1;
  uint8_t bit2 = (test >> 5) & 1;
  uint8_t bit3 = (test >> 4) & 1;
  uint8_t bit4 = (test >> 3) & 1;
  uint8_t bit5 = (test >> 2) & 1;
  uint8_t bit6 = (test >> 1) & 1;
  uint8_t bit7 = (test >> 0) & 1;

  return (bit7 << 7) | (bit6 << 6) | (bit5 << 5) | (bit4 << 4) | (bit3 << 3) | (bit2 << 2) |(bit1 << 1) | (bit0 << 0);
}

void test_bitrev() {
  for (uint32_t test = 0; test < 256; test ++) {
    if (bitrev((uint8_t)test) != flipped((uint8_t)test)) {
      halt(1);
    }
  }
}

void test_flash() {
  for (uint32_t start = FLASH_BASE; start < FLASH_BASE + 0x2000; start += 4) {
    if (flash_read(start) != (start & 0xff)) {
      halt(1);
    }
  }
}

int main() {
  test_flash();
  return 0;
}