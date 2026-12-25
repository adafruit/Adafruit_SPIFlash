/*
 * The MIT License (MIT)
 *
 * Copyright (c) 2019 hathach for Adafruit Industries
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */

#ifndef ADAFRUIT_FLASHTRANSPORT_H_
#define ADAFRUIT_FLASHTRANSPORT_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "flash_devices.h"

enum {
  SFLASH_CMD_READ = 0x03,      // Single Read
  SFLASH_CMD_FAST_READ = 0x0B, // Fast Read
  SFLASH_CMD_QUAD_READ = 0x6B, // 1 line address, 4 line data

  SFLASH_CMD_READ_JEDEC_ID = 0x9f,

  SFLASH_CMD_PAGE_PROGRAM = 0x02,
  SFLASH_CMD_QUAD_PAGE_PROGRAM = 0x32, // 1 line address, 4 line data

  SFLASH_CMD_READ_STATUS = 0x05,
  SFLASH_CMD_READ_STATUS2 = 0x35,

  SFLASH_CMD_WRITE_STATUS = 0x01,
  SFLASH_CMD_WRITE_STATUS2 = 0x31,

  SFLASH_CMD_ENABLE_RESET = 0x66,
  SFLASH_CMD_RESET = 0x99,

  SFLASH_CMD_WRITE_ENABLE = 0x06,
  SFLASH_CMD_WRITE_DISABLE = 0x04,

  SFLASH_CMD_ERASE_PAGE = 0x81,
  SFLASH_CMD_ERASE_SECTOR = 0x20,
  SFLASH_CMD_ERASE_BLOCK = 0xD8,
  SFLASH_CMD_ERASE_CHIP = 0xC7,

  SFLASH_CMD_4_BYTE_ADDR = 0xB7,
  SFLASH_CMD_3_BYTE_ADDR = 0xE9,
};

/// Constant that is (mostly) true to all external flash devices
enum {
  SFLASH_BLOCK_SIZE = 64 * 1024UL,
  SFLASH_SECTOR_SIZE = 4 * 1024,
  SFLASH_PAGE_SIZE = 256,
};

/// Abstract interface to the bus (SPI, QSPI or the MCU's own flash) used to
/// talk to the flash chip
class Adafruit_FlashTransport {
public:
  /// Initialize the transport
  virtual void begin(void) = 0;

  /// Deinitialize the transport
  virtual void end(void) = 0;

  /// Check whether the transport can use quad data lines
  /// @return true if quad mode is supported
  virtual bool supportQuadMode(void) = 0;

  /// Set clock speed in hertz
  /// @param write_hz Write clock speed in hertz
  /// @param read_hz  Read  clock speed in hertz
  virtual void setClockSpeed(uint32_t write_hz, uint32_t read_hz) = 0;

  /// Execute a single byte command e.g Reset, Write Enable
  /// @param command command code
  /// @return true if success
  virtual bool runCommand(uint8_t command) = 0;

  /// Execute a command with response data e.g Read Status, Read JEDEC
  /// @param command    command code
  /// @param response   buffer to hold data
  /// @param len        number of bytes to read
  /// @return true if success
  virtual bool readCommand(uint8_t command, uint8_t *response,
                           uint32_t len) = 0;

  /// Execute a command with data e.g Write Status,
  /// @param command    command code
  /// @param data       writing data
  /// @param len        number of bytes to read
  /// @return true if success
  virtual bool writeCommand(uint8_t command, uint8_t const *data,
                            uint32_t len) = 0;

  /// Erase external flash by address
  /// @param command  can be sector erase (0x20) or block erase 0xD8
  /// @param address  address to be erased
  /// @return true if success
  virtual bool eraseCommand(uint8_t command, uint32_t address) = 0;

  /// Read data from external flash contents. Typically it is implemented by
  /// quad read command 0x6B
  /// @param addr       address to read
  /// @param buffer     buffer to hold data
  /// @param len        number of byte to read
  /// @return true if success
  virtual bool readMemory(uint32_t addr, uint8_t *buffer, uint32_t len) = 0;

  /// Write data to external flash contents, flash sector must be previously
  /// erased first. Typically it uses quad write command 0x32
  /// @param addr       address to read
  /// @param data       writing data
  /// @param len        number of byte to read
  /// @return true if success
  virtual bool writeMemory(uint32_t addr, uint8_t const *data,
                           uint32_t len) = 0;

  /// Check whether the transport accesses the MCU's own flash, which the core
  /// has already detected and configured. On-chip transports must override this
  /// and getFlashDevice(); the default false makes begin() run JEDEC detection
  /// @return true if getFlashDevice() replaces the JEDEC detection
  virtual bool isOnChip(void) { return false; }

  /// Get the device description of an on-chip transport
  /// @return flash device, NULL if it could not be identified or the transport
  ///         is not on-chip
  virtual SPIFlash_Device_t *getFlashDevice(void) { return NULL; }

  /// Set the number of address bytes sent with each command
  /// @param addr_len number of address bytes: 2, 3 or 4 (begin() picks 2 for
  ///                 devices of 64KB or less, e.g. small FRAM)
  void setAddressLength(uint8_t addr_len) { _addr_len = addr_len; }

  /// Set the command used for memory reads
  /// @param cmd_read read command, e.g. SFLASH_CMD_READ or
  ///                 SFLASH_CMD_FAST_READ
  void setReadCommand(uint8_t cmd_read) { _cmd_read = cmd_read; }

protected:
  uint8_t _addr_len; ///< Number of bytes for address
  uint8_t _cmd_read; ///< Command used for read operation
};

#include "qspi/Adafruit_FlashTransport_QSPI.h"
#include "spi/Adafruit_FlashTransport_SPI.h"

#ifdef ARDUINO_ARCH_ESP32
#include "esp32/Adafruit_FlashTransport_ESP32.h"
#endif

#ifdef ARDUINO_ARCH_RP2040
#include "rp2040/Adafruit_FlashTransport_RP2040.h"
#endif

#endif /* ADAFRUIT_FLASHTRANSPORT_H_ */
