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

#ifndef ADAFRUIT_FLASHTRANSPORT_QSPI_H_
#define ADAFRUIT_FLASHTRANSPORT_QSPI_H_

/// Flash transport over the QSPI peripheral of the SAMD51 or nRF52840.
///
/// With IO2 or IO3 set to -1, data uses one line per direction (IO0 out, IO1
/// in) and the transport drives neither IO2 nor IO3: if the chip uses them as
/// WP, HOLD or RESET, the board must hold them inactive. The nRF52840 then
/// always reads with fast read (0x0B), the SAMD51 with what setReadCommand()
/// selects.
///
/// Addresses are always 3 bytes. In 1-line mode begin() of the flash object
/// fails for a chip that takes 2 (64KB or less, e.g. MB85RS64V) or 4 (above
/// 16MB); quad mode does not check.
class Adafruit_FlashTransport_QSPI : public Adafruit_FlashTransport {
private:
  int8_t _sck, _cs;
  int8_t _io0, _io1, _io2, _io3;

public:
  /// Create a QSPI transport on the given pins
  /// @param pinSCK clock pin
  /// @param pinCS  chip select pin
  /// @param pinIO0 data pin 0
  /// @param pinIO1 data pin 1
  /// @param pinIO2 data pin 2, -1 for 1-line mode
  /// @param pinIO3 data pin 3, -1 for 1-line mode
  Adafruit_FlashTransport_QSPI(int8_t pinSCK, int8_t pinCS, int8_t pinIO0,
                               int8_t pinIO1, int8_t pinIO2, int8_t pinIO3);

  /// Create a QSPI transport on the board's PIN_QSPI_* pins
  Adafruit_FlashTransport_QSPI(void);

  virtual void begin(void);
  virtual void end(void);

  virtual bool supportQuadMode(void) { return _io2 != -1 && _io3 != -1; }
  virtual bool supportAddressLength(uint8_t addr_len) {
    return supportQuadMode() || addr_len == 3;
  }

  virtual void setClockSpeed(uint32_t write_hz, uint32_t read_hz);

  virtual bool runCommand(uint8_t command);
  virtual bool readCommand(uint8_t command, uint8_t *response, uint32_t len);
  virtual bool writeCommand(uint8_t command, uint8_t const *data, uint32_t len);

  virtual bool eraseCommand(uint8_t command, uint32_t address);
  virtual bool readMemory(uint32_t addr, uint8_t *data, uint32_t len);
  virtual bool writeMemory(uint32_t addr, uint8_t const *data, uint32_t len);
};

#endif /* ADAFRUIT_FLASHTRANSPORT_QSPI_H_ */
