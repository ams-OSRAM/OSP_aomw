// aomw_drv2605l.cpp - driver for the TI DRV2605L haptic driver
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
#include <Arduino.h>         // Serial hidden in AORESULT_ASSERT
#include <aoosp.h>           // aoosp_exec_i2cwrite8()
#include <aomw_drv2605l.h> // own


// This (software) driver assumes a TI DRV2605L driver for haptic actuators 
// is connected to a SAID I2C bus. This driver is not multi-instance; it 
// can only control one DRV2605L; it must have I2C device address 
// AOMW_DRV2605L_DADDR7. In other words; this software is associated with 
// one haptic driver. The association is established with a call to 
// aomw_drv2605l_init(addr).

// This driver is currently at the bare minimum. It performs a setup, and
// has a two API functions, "set waveid" and "plays a buzz".

// Warning: missing clock pulse in AS1163
// The SAID (AS1163) omits sending a clock pulse for the ack bit of the last 
// byte of a read transaction. The DRV2605L can't fully handle this: every
// first (even) read succeeds, but every second (odd) read fails.


// Address of the SAID with I2C bridge connected to the haptic driver
static uint16_t aomw_drv2605l_saidaddr;   


// Registers of the DRV2605L - and register values
#define AOMW_DRV2605L_R00_STATUS               0x00   // Status
#define AOMW_DRV2605L_R01_MODE                 0x01   // Mode 
#define   AOMW_DRV2605L_R01_MODE_DEV_NORESET     0x00 
#define   AOMW_DRV2605L_R01_MODE_DEV_RESET       0x80   // Device reset (equivalent to power cycling). Auto clear bit 8
#define   AOMW_DRV2605L_R01_MODE_SBY_READY       0x00   
#define   AOMW_DRV2605L_R01_MODE_SBY_STANDBY     0x40
#define   AOMW_DRV2605L_R01_MODE_MODE_INTTRIG    0
#define   AOMW_DRV2605L_R01_MODE_MODE_EXTEDGE    1
#define   AOMW_DRV2605L_R01_MODE_MODE_EXTLEVEL   2
#define   AOMW_DRV2605L_R01_MODE_MODE_PWM        3
#define   AOMW_DRV2605L_R01_MODE_MODE_AUDIO      4
#define   AOMW_DRV2605L_R01_MODE_MODE_RTP        5
#define   AOMW_DRV2605L_R01_MODE_MODE_DIAG       6
#define   AOMW_DRV2605L_R01_MODE_MODE_AUTOCAL    7
#define AOMW_DRV2605L_R03_LIBRARY              0x03   // Library selection
#define   AOMW_DRV2605L_R03_LIBRARY_EMPTY        0x00
#define   AOMW_DRV2605L_R03_LIBRARY_ERMA         0x01
#define   AOMW_DRV2605L_R03_LIBRARY_ERMB         0x02
#define   AOMW_DRV2605L_R03_LIBRARY_ERMC         0x03
#define   AOMW_DRV2605L_R03_LIBRARY_ERMD         0x04
#define   AOMW_DRV2605L_R03_LIBRARY_ERME         0x05
#define   AOMW_DRV2605L_R03_LIBRARY_LRA          0x06
#define   AOMW_DRV2605L_R03_LIBRARY_ERMF         0x07
#define AOMW_DRV2605L_R04_WAVESEQ0             0x04   // Waveform sequencer 0
#define   AOMW_DRV2605L_R04_WAVESEQX_WAIT        0x80   // Other 7bits denote wait time (in 10ms steps)
#define   AOMW_DRV2605L_R04_WAVESEQX_ID(n)       (n)    // Wave form id to play
#define   AOMW_DRV2605L_R04_WAVESEQX_ENDOFSEQ            0
// .. up to 123 see datasheet
#define AOMW_DRV2605L_R05_WAVESEQ1             0x05   // Waveform sequencer 1
#define AOMW_DRV2605L_R06_WAVESEQ2             0x06   // Waveform sequencer 2
#define AOMW_DRV2605L_R07_WAVESEQ3             0x07   // Waveform sequencer 3
#define AOMW_DRV2605L_R08_WAVESEQ4             0x08   // Waveform sequencer 4
#define AOMW_DRV2605L_R09_WAVESEQ5             0x09   // Waveform sequencer 5
#define AOMW_DRV2605L_R0A_WAVESEQ6             0x0A   // Waveform sequencer 6
#define AOMW_DRV2605L_R0B_WAVESEQ7             0x0B   // Waveform sequencer 7
#define AOMW_DRV2605L_R0C_GO                   0x0C   // Go (plays WAVESEQ0..WAVESEQ7 until 0)
#define   AOMW_DRV2605L_R0C_GO_NOW               0x01   // start play command
#define AOMW_DRV2605L_R16_RATEDV               0x16   // Rated Voltage Register
#define AOMW_DRV2605L_R17_CLAMPV               0x17   // Overdrive clamp voltage
#define AOMW_DRV2605L_R1A_FEEDBACK             0x1A   // Feedback control
#define   AOMW_DRV2605L_R1A_FEEDBACK_MODE_ERM    0x00
#define   AOMW_DRV2605L_R1A_FEEDBACK_MODE_LRA    0x80
#define   AOMW_DRV2605L_R1A_FEEDBACK_BRAKE_1X    (0<<4)
#define   AOMW_DRV2605L_R1A_FEEDBACK_BRAKE_2X    (1<<4)
#define   AOMW_DRV2605L_R1A_FEEDBACK_BRAKE_3X    (2<<4)
#define   AOMW_DRV2605L_R1A_FEEDBACK_BRAKE_4X    (3<<4)
#define   AOMW_DRV2605L_R1A_FEEDBACK_BRAKE_6X    (4<<4)
#define   AOMW_DRV2605L_R1A_FEEDBACK_BRAKE_8X    (5<<4)
#define   AOMW_DRV2605L_R1A_FEEDBACK_BRAKE_16X   (6<<4)
#define   AOMW_DRV2605L_R1A_FEEDBACK_BRAKE_NO    (7<<4)
#define   AOMW_DRV2605L_R1A_FEEDBACK_LGAIN_LOW   (0<<2)
#define   AOMW_DRV2605L_R1A_FEEDBACK_LGAIN_MED   (1<<2)
#define   AOMW_DRV2605L_R1A_FEEDBACK_LGAIN_HIGH  (2<<2)
#define   AOMW_DRV2605L_R1A_FEEDBACK_LGAIN_XHIGH (3<<2)
#define   AOMW_DRV2605L_R1A_FEEDBACK_BGAIN_LOW   (0<<0)
#define   AOMW_DRV2605L_R1A_FEEDBACK_BGAIN_MED   (1<<0)
#define   AOMW_DRV2605L_R1A_FEEDBACK_BGAIN_HIGH  (2<<0)
#define   AOMW_DRV2605L_R1A_FEEDBACK_BGAIN_XHIGH (3<<0)
#define   AOMW_DRV2605L_R1A_FEEDBACK_DFT         (AOMW_DRV2605L_R1A_FEEDBACK_MODE_ERM | AOMW_DRV2605L_R1A_FEEDBACK_BRAKE_4X | AOMW_DRV2605L_R1A_FEEDBACK_LGAIN_MED | AOMW_DRV2605L_R1A_FEEDBACK_BGAIN_HIGH )
#define AOMW_DRV2605L_R1B_CONTROL1             0x1B   // Control 1
#define   AOMW_DRV2605L_R1B_CONTROL1_BOOST_DIS   0x00
#define   AOMW_DRV2605L_R1B_CONTROL1_BOOST_ENA   0x80
#define   AOMW_DRV2605L_R1B_CONTROL1_COUPLE_DIS  0x00
#define   AOMW_DRV2605L_R1B_CONTROL1_COUPLE_ENA  0x20
#define   AOMW_DRV2605L_R1B_CONTROL1_DTIME(n)    (n)
#define   AOMW_DRV2605L_R1B_CONTROL1_DFT         (AOMW_DRV2605L_R1B_CONTROL1_BOOST_ENA | AOMW_DRV2605L_R1B_CONTROL1_COUPLE_DIS | AOMW_DRV2605L_R1B_CONTROL1_DTIME(0x13) )
#define AOMW_DRV2605L_R1C_CONTROL2             0x1C   // Control 2
#define   AOMW_DRV2605L_R1C_CONTROL2_DIR_UN      0x00
#define   AOMW_DRV2605L_R1C_CONTROL2_DIR_BI      0x80
#define   AOMW_DRV2605L_R1C_CONTROL2_BRAKE_DIS   0x00
#define   AOMW_DRV2605L_R1C_CONTROL2_BRAKE_ENA   0x40
#define   AOMW_DRV2605L_R1C_CONTROL2_STIME_150US (0<<4)
#define   AOMW_DRV2605L_R1C_CONTROL2_STIME_200US (1<<4)
#define   AOMW_DRV2605L_R1C_CONTROL2_STIME_250US (2<<4)
#define   AOMW_DRV2605L_R1C_CONTROL2_STIME_300US (3<<4)
#define   AOMW_DRV2605L_R1C_CONTROL2_BTIME(n)    ((n)<<2)
#define   AOMW_DRV2605L_R1C_CONTROL2_ITIME(n)    ((n)<<0)


/*!
    @brief  Configures the wave form to play with subsequent 
            `aomw_drv2605l_go()` commands.
    @param  waveid
            One of the AOMW_DRV2605L_WAVEID_XXX wave id's.
    @return aoresult_ok              if successful
            aoresult_dev_wrongval    if `waveid` is out of range
            other                    OSP (communication) error or I2C error
    @note   The haptic driver is controlled via OSP, hence the possibility 
            for telegram transmission errors.
    @note   The wave form is played till completion, then stops.
*/
aoresult_t aomw_drv2605l_setwaveid(int waveid) {
  AORESULT_ASSERT(aomw_drv2605l_saidaddr!=0); // Forgot aomw_drv2605l_init()?
  if( waveid<AOMW_DRV2605L_WAVEID_MIN || waveid>AOMW_DRV2605L_WAVEID_MAX ) return aoresult_dev_wrongval;
  uint8_t buf[1];
  aoresult_t result;
  
  // Setup wave form to play
  buf[0] =AOMW_DRV2605L_R04_WAVESEQX_ID(waveid);
  result = aoosp_exec_i2cwrite8(aomw_drv2605l_saidaddr, AOMW_DRV2605L_DADDR7, AOMW_DRV2605L_R04_WAVESEQ0, buf, 1);
  if( result!=aoresult_ok ) return result;
  
  // For now we only support singleton sequences
  buf[0] = AOMW_DRV2605L_R04_WAVESEQX_ENDOFSEQ;
  result = aoosp_exec_i2cwrite8(aomw_drv2605l_saidaddr, AOMW_DRV2605L_DADDR7, AOMW_DRV2605L_R05_WAVESEQ1, buf, 1);
  if( result!=aoresult_ok ) return result;
  
  return aoresult_ok;
}


/*!
    @brief  Triggers the haptic driver to play the configured wave form.
    @return aoresult_ok              if successful
            other                    OSP (communication) error or I2C error
    @note   The haptic driver is controlled via OSP, hence the possibility 
            for telegram transmission errors.
    @note   This routine assumes a haptic driver is associated with this
            library via `aomw_drv2605l_init()`.
    @note   The wave form is played till completion, then stops.
*/
aoresult_t aomw_drv2605l_go() {
  AORESULT_ASSERT(aomw_drv2605l_saidaddr!=0); // Forgot aomw_drv2605l_init()?
  uint8_t buf[1];
  aoresult_t result;
  
  // Send GO command
  buf[0] = AOMW_DRV2605L_R0C_GO_NOW;
  result = aoosp_exec_i2cwrite8(aomw_drv2605l_saidaddr, AOMW_DRV2605L_DADDR7, AOMW_DRV2605L_R0C_GO, buf, 1);
  if( result!=aoresult_ok ) return result;
  
  return aoresult_ok;
}


// === main =================================================================


/*!
    @brief  Tests if an DRV2605L haptic driver is connected to the I2C 
            bus of OSP node (SAID) with address `addr`.
    @param  addr
            The OSP address of a SAID with an I2C bridge.
    @return aoresult_ok              if driver is present on the I2C bus of addr
            aoresult_dev_noi2cdev    if driver is not found on the I2C bus of addr
            aoresult_dev_noi2cbridge if addr has no I2C bridge
            other                    OSP (communication) errors
    @note   The driver is controlled via OSP, hence the possibility 
            for telegram transmission errors.
    @note   This routine assumes the haptic driver has I2C device address
            AOMW_DRV2605L_DADDR7.
    @note   Sends I2C telegrams, so OSP must be initialized, eg via a call
            to aoosp_exec_resetinit(), and the I2C bus must be powered, eg via 
            a call to aoosp_exec_i2cpower(). Function aomw_topo_build()
            ensures both.
*/
aoresult_t aomw_drv2605l_present(uint16_t addr ) {
  aoresult_t result;
  uint8_t buf[1];
  
  // Check if addr has I2C bridge
  int enable;
  result= aoosp_exec_i2cenable_get(addr, &enable); 
  if( result!=aoresult_ok ) return result;
  if( !enable ) return aoresult_dev_noi2cbridge;

  // Reset
  buf[0]= AOMW_DRV2605L_R01_MODE_DEV_RESET | AOMW_DRV2605L_R01_MODE_SBY_READY | AOMW_DRV2605L_R01_MODE_MODE_INTTRIG ;
  result = aoosp_exec_i2cwrite8(addr, AOMW_DRV2605L_DADDR7, AOMW_DRV2605L_R01_MODE, buf, 1);
  if( result==aoresult_dev_i2cnack || result==aoresult_dev_i2ctimeout ) return aoresult_dev_noi2cdev;
  if( result!=aoresult_ok ) return result;

  // "Clear reset" - not needed according to datasheet, but seems to be needed
  buf[0]= AOMW_DRV2605L_R01_MODE_DEV_NORESET | AOMW_DRV2605L_R01_MODE_SBY_READY | AOMW_DRV2605L_R01_MODE_MODE_INTTRIG ;
  result = aoosp_exec_i2cwrite8(addr, AOMW_DRV2605L_DADDR7, AOMW_DRV2605L_R01_MODE, buf, 1);
  if( result==aoresult_dev_i2cnack || result==aoresult_dev_i2ctimeout ) return aoresult_dev_noi2cdev;
  if( result!=aoresult_ok ) return result;

  // Get device ID
  uint8_t buf1[1]={0xAA};
  result = aoosp_exec_i2cread8(addr, AOMW_DRV2605L_DADDR7, AOMW_DRV2605L_R00_STATUS, buf1, 1);
  // Due to "missing clock pulse issue in AS1163" we need to clear the comms error state of DRV2605L by reading it again
  uint8_t buf2[1];
  result = aoosp_exec_i2cread8(addr, AOMW_DRV2605L_DADDR7, AOMW_DRV2605L_R00_STATUS, buf2, 1);
  // Check device id for success 
  if( (buf1[0]>>5) != 0b111 ) return aoresult_dev_noi2cdev;

 
  // Real error
  return aoresult_ok;
}


/*!
    @brief  Associates this software driver to the DRV2605L haptic driver
            connected to the I2C bus of OSP node (SAID) with address `addr`.
    @param  addr
            The OSP address of a SAID with an I2C bridge with a haptic driver.
    @return aoresult_ok           if init was successful
            other error code      if there is a (communications) error
    @note   The haptic driver is controlled via OSP, hence the possibility 
            for telegram transmission errors.
    @note   This routine assumes the haptic driver has I2C device address
            AOMW_DRV2605L_DADDR7.
    @note   It is allowed to call this function again, to associate this
            driver with a different haptic driver.
    @note   Sends I2C telegrams, so OSP must be initialized, eg via a call
            to aoosp_exec_resetinit(), and the I2C bus must be powered, eg via 
            a call to aoosp_exec_i2cpower(). Function aomw_topo_build()
            ensures both.
    @note   The DRV2605L needs a work-around for the "missing clock pulse in 
            AS1163" issue. Therefore, do not use plain `aomw_topo_i2cfind()`,
            because it misses the workaround.
*/
aoresult_t aomw_drv2605l_init(uint16_t addr) {
  aoresult_t result;
  uint8_t buf[1];
  
  // Record address of the SAID with I2C bridge
  aomw_drv2605l_saidaddr= addr;

  // default I2C bus speed of 100kHz is ok
  // result= aoosp_send_seti2ccfg(addr, AOOSP_I2CCFG_FLAGS_DEFAULT, AOOSP_I2CCFG_SPEED_DEFAULT);
  // if( result!=aoresult_ok ) return result;

  // Reset
  buf[0]= AOMW_DRV2605L_R01_MODE_DEV_RESET | AOMW_DRV2605L_R01_MODE_SBY_READY | AOMW_DRV2605L_R01_MODE_MODE_INTTRIG ;
  result = aoosp_exec_i2cwrite8(addr, AOMW_DRV2605L_DADDR7, AOMW_DRV2605L_R01_MODE, buf, 1);
  if( result!=aoresult_ok ) return result;

  // "Clear reset" - not needed according to datasheet, but we seem to need it
  buf[0]= AOMW_DRV2605L_R01_MODE_DEV_NORESET | AOMW_DRV2605L_R01_MODE_SBY_READY | AOMW_DRV2605L_R01_MODE_MODE_INTTRIG ;
  result = aoosp_exec_i2cwrite8(addr, AOMW_DRV2605L_DADDR7, AOMW_DRV2605L_R01_MODE, buf, 1);
  if( result!=aoresult_ok ) return result;
  
  // Select library ERM B
  buf[0]= AOMW_DRV2605L_R03_LIBRARY_ERMB;
  result = aoosp_exec_i2cwrite8(addr, AOMW_DRV2605L_DADDR7, AOMW_DRV2605L_R03_LIBRARY, buf, 1);
  if( result!=aoresult_ok ) return result;

  // Feedback
  buf[0]= AOMW_DRV2605L_R1A_FEEDBACK_MODE_ERM | AOMW_DRV2605L_R1A_FEEDBACK_BRAKE_2X | AOMW_DRV2605L_R1A_FEEDBACK_LGAIN_XHIGH | AOMW_DRV2605L_R1A_FEEDBACK_BGAIN_XHIGH;
  result = aoosp_exec_i2cwrite8(addr, AOMW_DRV2605L_DADDR7, AOMW_DRV2605L_R1A_FEEDBACK, buf, 1);
  if( result!=aoresult_ok ) return result;

  // Control 1
  buf[0]= AOMW_DRV2605L_R1B_CONTROL1_BOOST_ENA | AOMW_DRV2605L_R1B_CONTROL1_COUPLE_DIS | AOMW_DRV2605L_R1B_CONTROL1_DTIME(0x0F);
  result = aoosp_exec_i2cwrite8(addr, AOMW_DRV2605L_DADDR7, AOMW_DRV2605L_R1B_CONTROL1, buf, 1);
  if( result!=aoresult_ok ) return result;

  // Control 2
  buf[0]= AOMW_DRV2605L_R1C_CONTROL2_DIR_BI | AOMW_DRV2605L_R1C_CONTROL2_BRAKE_DIS | AOMW_DRV2605L_R1C_CONTROL2_STIME_150US | AOMW_DRV2605L_R1C_CONTROL2_BTIME(3) | AOMW_DRV2605L_R1C_CONTROL2_ITIME(3);
  result = aoosp_exec_i2cwrite8(addr, AOMW_DRV2605L_DADDR7, AOMW_DRV2605L_R1C_CONTROL2, buf, 1);
  if( result!=aoresult_ok ) return result;
  
  // Rated voltage
  buf[0]= 0x7E;
  result = aoosp_exec_i2cwrite8(addr, AOMW_DRV2605L_DADDR7, AOMW_DRV2605L_R16_RATEDV, buf, 1);
  if( result!=aoresult_ok ) return result;

  // Overdrive clamp voltage
  buf[0]= 0xEC;
  result = aoosp_exec_i2cwrite8(addr, AOMW_DRV2605L_DADDR7, AOMW_DRV2605L_R17_CLAMPV, buf, 1);
  if( result!=aoresult_ok ) return result;

  // Setup wave forms to play
  aomw_drv2605l_setwaveid(AOMW_DRV2605L_WAVEID_STRONGCLICK100);
  if( result!=aoresult_ok ) return result;

  return result;
}


