// aomw_as7100mi.h - API for the multi-instance driver for ams-OSRAM AS7100 sensor for proximity and optical force sensing
/*****************************************************************************
 * Copyright 2025-2026 by ams OSRAM AG                                       *
 * All rights are reserved.                                                  *
 *                                                                           *
 * IMPORTANT - PLEASE READ CAREFULLY BEFORE COPYING, INSTALLING OR USING     *
 * THE SOFTWARE.                                                             *
 *                                                                           *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS       *
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT         *
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS         *
 * FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT  *
 * OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,     *
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT          *
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,     *
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY     *
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT       *
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE     *
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.      *
 *****************************************************************************/
#ifndef _AOMW_AS7100MI_H_
#define _AOMW_AS7100MI_H_


#include <stdint.h>     // uint16_t
#include <aoresult.h>   // aoresult_t


// Some constants
#define AOMW_AS7100MI_DADDR7_SAIDTOUCH AOMW_AS7100MI_DADDR7_REV1     // The 7 bits I2C device address of the AS7100 used by this driver
#define AOMW_AS7100MI_DADDR7_REV0                               0x39 // The 7 bits I2C device address of the AS7100 revision 0
#define AOMW_AS7100MI_DADDR7_REV1                               0x55 // The 7 bits I2C device address of the AS7100 revision 1 (alternatives are 0x51,0x52,0x53)
#define AOMW_AS7100MI_SILICON_ID                                0xE2 // The ID reported by AS7100, as checked in aomw_as7100mi_init()


class aomw_as7100mi_t {
  public:
    aoresult_t init(uint16_t addr, uint8_t daddr7);                  // A "macro" that begin's, reset's, conf's and start's the sensor.
    uint8_t    addr() { return _addr; }                              // Returns SAIDs OSP address
    aoresult_t data_avail(int*avail);                                // Checks if the AS7100 has data available.
    aoresult_t data_get(int*data20);                                 // Reads and returns the "OFS counts" of the AS7100
    aoresult_t statussat_get(uint8_t *sat);                          // Gets saturation status
  public: // advanced                                                
    aoresult_t begin(uint16_t addr, uint8_t daddr7);                 // Configures I2C device address on the bus (7 bits, ie without r/w)
    aoresult_t reset();                                              // Issue a chip reset (via I2C, alternative would be to use EN pin).
    aoresult_t conf(int proxperiod_us=25000, int sampletime_us=2500, 
      int ledcurrent_ua=15000, int againfact=1 );                    // Performs a semi-hardwired configuration for OFS
    aoresult_t start();                                              // Triggers the AS7100 to start continuous measurements
  private:                                                           
    aoresult_t i2cwrite(int raddr, uint32_t rval, int size);         // Writes size (LSB) bytes `rval` to register `raddr`
    aoresult_t i2cread (int raddr, uint32_t*rval, int size);         // Read size bytes from register `raddr` into the LSB bytes of `rval`
    uint16_t   _addr;                                                // OSP node address where the AS7100 is attached to
    uint8_t    _daddr7;                                              // Device address on the I2C bus (7 bits, ie without r/w)
};


// Tests if an AS7100 OFS sensor with address daddr7 is connected to the I2C bus of OSP node (SAID) with address `addr`.
aoresult_t aomw_as7100mi_present(uint16_t addr, uint8_t daddr7=AOMW_AS7100MI_DADDR7_SAIDTOUCH);


#endif







