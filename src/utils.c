#include "./utils.h"

#define X25045_WREN  0x06
#define X25045_RDSR  0x05
#define X25045_WRSR  0x01
#define X25045_WD_MASK   0x30
#define X25045_WD_DISABLE 0x30
#define X25045_BL_MASK   0x0C

void clock_demultiplexer(void) {
  DEMULT_CS1 = 0b0;
  DEMULT_CS1 = 0b1;
}

void clear_screen(void) {
  for(char group = 0; group < 16; group++) {
    XBYTE[group << 8] = 0b0000000;
    clock_demultiplexer();
  }
}

static unsigned char x25045_xfer(unsigned char val) {
  unsigned char i;
  unsigned char in = 0;
  for (i = 0; i < 8; i++) {
    PROM_SI = (val & 0x80) ? 1 : 0;
    val <<= 1;
    PROM_SCK = 1;
    in <<= 1;
    if (PROM_SO) {
      in |= 1;
    }
    PROM_SCK = 0;
  }
  return in;
}

static unsigned char x25045_rdsr(void) {
  unsigned char sr;
  PROM_CS_ = 0;
  x25045_xfer(X25045_RDSR);
  sr = x25045_xfer(0xFF);
  PROM_CS_ = 1;
  return sr;
}

void watchdog_kick(void) {
  /* Falling edge on CS resets the X25045 watchdog. Leave CS high afterwards
   * so the timeout does not expire while the line is held low. */
  PROM_CS_ = 0;
  PROM_CS_ = 1;
}

void watchdog_init(void) {
  PROM_CS_ = 1;
  PROM_SCK = 0;
  PROM_SI = 0;
  PROM_SO = 1; /* quasi-bidirectional input; do not fight the X25045 SO pin */
  watchdog_kick();
}

void watchdog_disable(void) {
  unsigned char sr;
  unsigned char wr;

  sr = x25045_rdsr();
  /* 0xFF means the chip is missing (SO pulled up) or already open-bus. */
  if (sr == 0xFF) {
    return;
  }
  if ((sr & X25045_WD_MASK) == X25045_WD_DISABLE) {
    return;
  }

  wr = (sr & X25045_BL_MASK) | X25045_WD_DISABLE;

  PROM_CS_ = 0;
  x25045_xfer(X25045_WREN);
  PROM_CS_ = 1;

  PROM_CS_ = 0;
  x25045_xfer(X25045_WRSR);
  x25045_xfer(wr);
  PROM_CS_ = 1;
}
