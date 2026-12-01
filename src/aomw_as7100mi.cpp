// aomw_as7100mi.cpp - multi-instance driver for ams-OSRAM AS7100 sensor for proximity and optical force sensing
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
#include <aomw_as7100mi.h>   // own


// === Registers of the AS7100 =================================================


// UNIQUE ID
#define AOMW_AS7100MI_R00_IC_ID0               0x00
#define AOMW_AS7100MI_R01_IC_ID1               0x01
#define AOMW_AS7100MI_R02_IC_ID2               0x02
#define AOMW_AS7100MI_R03_IC_ID3               0x03
#define AOMW_AS7100MI_R04_IC_ID4               0x04
#define AOMW_AS7100MI_R05_IC_ID5               0x05
#define AOMW_AS7100MI_R06_LED_ID0              0x06
#define AOMW_AS7100MI_R07_LED_ID1              0x07
// DEVICE CONFIGURATION
#define AOMW_AS7100MI_R10_I2C_CFG              0x10
#define AOMW_AS7100MI_R11_OSC_CFG              0x11
#define AOMW_AS7100MI_R12_INT_CFG              0x12
#define AOMW_AS7100MI_R13_SYNC_CFG             0x13
#define AOMW_AS7100MI_R14_IO_CFG               0x14
#define AOMW_AS7100MI_R15_REF_CFG1             0x15
#define AOMW_AS7100MI_R16_REF_CFG2             0x16
#define AOMW_AS7100MI_R17_LDR_CFG1             0x17
#define AOMW_AS7100MI_R18_MOD_CFG1             0x18
#define AOMW_AS7100MI_R19_VLEDMON_CFG          0x19
// AUTO ZERO CONFIGURATION
#define AOMW_AS7100MI_R20_AZ_CFG1              0x20
#define AOMW_AS7100MI_R21_AZ_CFG2              0x21
#define AOMW_AS7100MI_R22_AZ_CFG3              0x22
#define AOMW_AS7100MI_R23_CH1_AZ_OFFSET_0      0x23
#define AOMW_AS7100MI_R24_CH1_AZ_OFFSET_1      0x24
#define AOMW_AS7100MI_R25_CH2_AZ_OFFSET_0      0x25
#define AOMW_AS7100MI_R26_CH2_AZ_OFFSET_1      0x26
// ADC CONFIGURATION
#define AOMW_AS7100MI_R30_LTFADC_CFG1          0x30
#define AOMW_AS7100MI_R31_LTFADC_CFG2          0x31
#define AOMW_AS7100MI_R32_LTFADC_CFG3          0x32
#define AOMW_AS7100MI_R33_LTFADC_CFG4          0x33
#define AOMW_AS7100MI_R34_LTFADC_CFG5          0x34
#define AOMW_AS7100MI_R35_LTFADC_CFG6          0x35
#define AOMW_AS7100MI_R36_LTFADC_CFG7          0x36
#define AOMW_AS7100MI_R37_LTFADC_CFG8          0x37
#define AOMW_AS7100MI_R38_LTFADC_CFG9          0x38
// MODULATOR DATA
#define AOMW_AS7100MI_R48_MOD1_COARSE_DATA1_0  0x48
#define AOMW_AS7100MI_R49_MOD1_COARSE_DATA1_1  0x49
#define AOMW_AS7100MI_R4A_MOD1_COARSE_DATA2_0  0x4A
#define AOMW_AS7100MI_R4B_MOD1_COARSE_DATA2_1  0x4B
#define AOMW_AS7100MI_R4C_MOD2_COARSE_DATA1_0  0x4C
#define AOMW_AS7100MI_R4D_MOD2_COARSE_DATA1_1  0x4D
#define AOMW_AS7100MI_R4E_MOD2_COARSE_DATA2_0  0x4E
#define AOMW_AS7100MI_R4F_MOD2_COARSE_DATA2_1  0x4F
// PROXIMITY CONFIGURATION
#define AOMW_AS7100MI_R50_PRX_CFG1             0x50
#define AOMW_AS7100MI_R51_PRX_CFG2             0x51
#define AOMW_AS7100MI_R52_PRX_CFG3             0x52
#define AOMW_AS7100MI_R53_PRX_PERIOD_0         0x53
#define AOMW_AS7100MI_R54_PRX_PERIOD_1         0x54
#define AOMW_AS7100MI_R55_PRX_PERIOD_2         0x55
#define AOMW_AS7100MI_R56_PRX_WAIT_TIME        0x56
// PROXIMITY DATA
#define AOMW_AS7100MI_R57_PRX_DATA_MOD1_0      0x57
#define AOMW_AS7100MI_R58_PRX_DATA_MOD1_1      0x58
#define AOMW_AS7100MI_R59_PRX_DATA_MOD1_2      0x59
#define AOMW_AS7100MI_R5A_PRX_DATA_MOD2_0      0x5A
#define AOMW_AS7100MI_R5B_PRX_DATA_MOD2_1      0x5B
#define AOMW_AS7100MI_R5C_PRX_DATA_MOD2_2      0x5C
// LED CONTROL
#define AOMW_AS7100MI_R60_LED_ISINK1           0x60
#define AOMW_AS7100MI_R61_LED_ISINK2           0x61
#define AOMW_AS7100MI_R62_LED_WAIT_TIME_0      0x62
#define AOMW_AS7100MI_R63_LED_WAIT_TIME_1      0x63
#define AOMW_AS7100MI_R64_LED_ON_TIME_0        0x64
#define AOMW_AS7100MI_R65_LED_ON_TIME_1        0x65
// PD SELECTION
#define AOMW_AS7100MI_R68_PDSEL_MOD1_SUB1      0x68
#define AOMW_AS7100MI_R69_PDSEL_MOD1_SUB2      0x69
#define AOMW_AS7100MI_R6A_PDSEL_MOD2_SUB1      0x6A
#define AOMW_AS7100MI_R6B_PDSEL_MOD2_SUB2      0x6B
// SAMPLE TIME
#define AOMW_AS7100MI_R70_SAMPLE_TIME_0        0x70
#define AOMW_AS7100MI_R71_SAMPLE_TIME_1        0x71
// PROXIMITY CONFIGURATION
#define AOMW_AS7100MI_R78_PP_MOD1_XTALK_0      0x78
#define AOMW_AS7100MI_R79_PP_MOD1_XTALK_1      0x79
#define AOMW_AS7100MI_R7A_PP_MOD2_XTALK_0      0x7A
#define AOMW_AS7100MI_R7B_PP_MOD2_XTALK_1      0x7B
#define AOMW_AS7100MI_R7C_PP_MOD_GAIN          0x7C
#define AOMW_AS7100MI_R7D_PP_DATA_WRITE        0x7D
#define AOMW_AS7100MI_R80_PRX_SEL              0x80
#define AOMW_AS7100MI_R81_PRX_OVS              0x81
#define AOMW_AS7100MI_R82_PRX_THH_0            0x82
#define AOMW_AS7100MI_R83_PRX_THH_1            0x83
#define AOMW_AS7100MI_R84_PRX_THL_0            0x84
#define AOMW_AS7100MI_R85_PRX_THL_1            0x85
// TEMPERATURE DATA
#define AOMW_AS7100MI_R88_TEMP_DATA_0          0x88
#define AOMW_AS7100MI_R89_TEMP_DATA_1          0x89
// IRQ CONTROL
#define AOMW_AS7100MI_R8E_IRQ_CONTROL          0x8E
#define AOMW_AS7100MI_R8F_IRQ_ENABLE           0x8F
// CRC
#define AOMW_AS7100MI_RC0_I2C_CRC_READ         0xC0
#define AOMW_AS7100MI_RC1_I2C_CRC_WRITE        0xC1
#define AOMW_AS7100MI_RC2_I2C_CRC_CTRL         0xC2
// FIFO CONTROL
#define AOMW_AS7100MI_RD0_FIFO_THRESHOLD       0xD0
#define AOMW_AS7100MI_RD1_FIFO_CTRL            0xD1
#define AOMW_AS7100MI_RD2_RINGBUF_CTRL         0xD2
// CHIP ID
#define AOMW_AS7100MI_RED_SILICON_ID           0xED
#define AOMW_AS7100MI_REE_REVISION             0xEE
// DEVICE CONTROL
#define AOMW_AS7100MI_REF_CHIP_CTRL            0xEF
#define AOMW_AS7100MI_RF0_CONTROL              0xF0
// SYNC CONTROL
#define AOMW_AS7100MI_RF1_SYNC_DELAY_0         0xF1
#define AOMW_AS7100MI_RF2_SYNC_DELAY_1         0xF2
// WAKEUP CONTROL
#define AOMW_AS7100MI_RF3_WAKEUP_DELAY         0xF3
// STANDBY CONTROL
#define AOMW_AS7100MI_RF4_STANDBY_EN           0xF4
// STATUS REGISTERS
#define AOMW_AS7100MI_RF5_STATUS_MISC          0xF5
#define AOMW_AS7100MI_RF6_STATUS_CNTRL         0xF6
#define AOMW_AS7100MI_RF7_STATUS_SAT           0xF7
#define AOMW_AS7100MI_RF8_STATUS_PRX           0xF8
#define AOMW_AS7100MI_RF9_STATUS               0xF9
// FIFO
#define AOMW_AS7100MI_RFA_FIFO_LEVEL0          0xFA
#define AOMW_AS7100MI_RFB_FIFO_LEVEL1          0xFB
#define AOMW_AS7100MI_RFC_FIFO0                0xFC
#define AOMW_AS7100MI_RFD_FIFO1                0xFD
#define AOMW_AS7100MI_RFE_FIFO2                0xFE
#define AOMW_AS7100MI_RFF_FIFO3                0xFF


// === Private methods =========================================================


// Writes `size` (LSB) bytes `rval` to register `raddr`
// When using this function with size==3 a warning will be issued by aospi.
//   WARNING: telegram has PSI of 5; older OSP nodes do not support that
// The reason is that it writes 3 bytes, which, together with the device 
// and register address requires a telegram with a payload of 5 bytes. 
// SAIDs can handle that, but older OSP nodes like RGBIs not.
aoresult_t aomw_as7100mi_t::i2cwrite(int raddr, uint32_t rval, int size) {
  if( size<1 || size>4 ) return aoresult_assert; // since rval is uint32_t size has to be 1,2,3,4
  if( (size<4) && (rval >> (8*size)) ) return aoresult_assert; // there are 1 bits outside the lowest `size` bits in rval

  aoresult_t result;
  uint8_t buf[4] = { (uint8_t)(rval>>0), (uint8_t)(rval>>8), (uint8_t)(rval>>16), (uint8_t)(rval>>24) };

  result= aoosp_exec_i2cwrite8(_addr,_daddr7, raddr, buf, size );
  if( result!=aoresult_ok ) return result;
  
  return aoresult_ok;
}


// Read `size` bytes from register `raddr` into the LSB bytes of `rval`
aoresult_t aomw_as7100mi_t::i2cread(int raddr, uint32_t*rval, int size) {
  if( size<1 || size>4 ) return aoresult_assert; // since rval is uint32_t size has to be 1,2,3,4

  aoresult_t result;
  uint8_t buf[4] = {0,0,0,0};
  
  result= aoosp_exec_i2cread8(_addr,_daddr7, raddr,buf,size);
  if( result!=aoresult_ok ) return result;

  *rval = buf[0] + 256*(buf[1]+256*(buf[2]+256L*buf[3]));
  
  return aoresult_ok;
}


// === Public methods (advanced) ===============================================
// todo: add doc-comments for the public functions


// Configures the target address: OSP node address and I2C device address (7 bits, ie without r/w).
aoresult_t aomw_as7100mi_t::begin(uint16_t addr, uint8_t daddr7) {
  _addr   = addr;
  _daddr7 = daddr7;
  return aoresult_ok;
}


// Issues a chip reset (via I2C, alternative would be to use EN pin).
aoresult_t aomw_as7100mi_t::reset() {
  aoresult_t result = i2cwrite(AOMW_AS7100MI_REF_CHIP_CTRL, 1, 1);
  delay(1); // Give AS7100 time to reset
  return result;
}


// Performs a hardwired configuration for OFS
aoresult_t aomw_as7100mi_t::conf(int proxperiod_us, int sampletime_us, int ledcurrent_ua, int againfact ) {
  // suffix numbers indicates number of bits in register bit field
  int period20 = (proxperiod_us*7+5)/10; // proxperiod 25000 us: 0x0445C >> 25000.000 us
  int sample11 = (sampletime_us*7+5)/10; // sampletime 2500 us: 0x6D6 >> 2501.429 us

  int irangelo1 = ledcurrent_ua<=25000;           // 1=25mA, 0=250mA
  int imax      = irangelo1 ? 25*1000 : 250*1000; // either 25 000 or 250 000 uA
  int isink6  = (63*ledcurrent_ua+imax/2)/imax;   // ledcurrent 15000 uA: 1 25000 0x26 >> 15.079 uA

  if( againfact<1 )                 return aoresult_assert; // againfact<1
  int again3=0; for( int i=0; i<8; i++ ) if( againfact & (1<<i) ) { again3=i; break; }
  if( againfact & ~(1<<again3) )    return aoresult_assert; // againfact not pow of 2
  
  // Serial.printf("proxperiod %d us: 0x%05X >> %.3f us\n", proxperiod_us, period20, period20/0.7);
  // Serial.printf("sampletime %d us: 0x%03X >> %.3f us\n", sampletime_us, sample11, (sample11+1)/0.7);
  // Serial.printf("ledcurrent %d uA: %d %d 0x%02X >> %.3f uA\n", ledcurrent_ua, irangelo1, imax, isink6, isink6*imax/63.0/1000);
  // Serial.printf("againfact  %d x : 0x%02X >> %d x\n", againfact, again3, 1<<again3);
  
  if(      period20 >= 1<<20    ) return aoresult_assert; // proxperiod exceeds 20 bits
  if(      sample11 >= 1<<11    ) return aoresult_assert; // sampletime exceeds 11 bits
  if(    9*sample11 >= period20 ) return aoresult_assert; // 9*sampletime exceeds proxperiod
  if( ledcurrent_ua > 250000    ) return aoresult_assert; // ledcurrent exceeds 250 mA

  // ---- configure register values ----
  // Assumes all registers are at default value - as aomw_as7100mi_t::reset() establishes
  // Try to not use write3() since that gives warnings.
  aoresult_t result= aoresult_ok;
  if( result==aoresult_ok ) result=i2cwrite(AOMW_AS7100MI_R11_OSC_CFG,0x01,1);             // osc_on=1(=enable)
  if( result==aoresult_ok ) result=i2cwrite(AOMW_AS7100MI_R15_REF_CFG1,0x1D,1);            // from GUI
  if( result==aoresult_ok ) result=i2cwrite(AOMW_AS7100MI_R17_LDR_CFG1,irangelo1<<5,1);    // irangelo1=1(=25mA)
  if( result==aoresult_ok ) result=i2cwrite(AOMW_AS7100MI_R34_LTFADC_CFG5,again3,1);       // mod1_gain1
  if( result==aoresult_ok ) result=i2cwrite(AOMW_AS7100MI_R53_PRX_PERIOD_0,period20,4);    // (0x0445C)/700000=25ms // NOTE should be write3 but that gives warning. write4 puts AOMW_AS7100MI_R56_PRX_WAIT_TIME to 0 which is OK
  if( result==aoresult_ok ) result=i2cwrite(AOMW_AS7100MI_R60_LED_ISINK1,isink6,1);        // 0x26*25mA/63(=15mA), see LDR_CFG1.irange for max current
  if( result==aoresult_ok ) result=i2cwrite(AOMW_AS7100MI_R64_LED_ON_TIME_0,sample11,2);   // (0x6D6)/700000=2.5ms
  if( result==aoresult_ok ) result=i2cwrite(AOMW_AS7100MI_R68_PDSEL_MOD1_SUB1,0x03,1);     // pdsel_mod1_sub1=3=(=photodiode1&2)
  if( result==aoresult_ok ) result=i2cwrite(AOMW_AS7100MI_R70_SAMPLE_TIME_0,sample11,2);   // (0x6D6+1)/700000=2.5ms // NOTE +1 ?
  if( result==aoresult_ok ) result=i2cwrite(AOMW_AS7100MI_R7D_PP_DATA_WRITE,0b00000001,1); // pp_wdata_en=1 (ADC1 to FIFO) pp_wdata_sub=0
  if( result==aoresult_ok ) result=i2cwrite(AOMW_AS7100MI_R80_PRX_SEL,0b00000100,1);       // prx_sub_sel=1(=ss1), prx_data_sel=0(=mod1)
  if( result==aoresult_ok ) result=i2cwrite(AOMW_AS7100MI_RF0_CONTROL,0b00010110,1);       // sync_en=0, sync_edge=0, prx_en=1, ic_en=0, cc_en=1, az_en=1, start=0

  return result;
}


// Triggers the AS7100 to start continuous measurements
aoresult_t aomw_as7100mi_t::start() {
  aoresult_t result;
  uint32_t ctrl;

  // regRead
  result= i2cread(AOMW_AS7100MI_RF0_CONTROL,&ctrl,1);
  if( result!=aoresult_ok ) return result;
  // Modify
  ctrl |= 0x01; // start=1                                                       
  // Write
  result= i2cwrite(AOMW_AS7100MI_RF0_CONTROL, ctrl,1 );
  if( result!=aoresult_ok ) return result;
  
  return aoresult_ok;
}


// === Public methods (standard) ===============================================


/*!
    @brief  Associates a software driver to an AS7100 OFS sensor.
            Shorthand for  begin()s, reset()s, conf()s, and start()s.
            If a different "conf" is needed, call the advanced methods 
            instead of `init()`.
    @param  addr
            The OSP address of a SAID with an I2C bridge with a OFS sensor.
    @param  daddr7
            The 7-bits I2C address of the AS7100.
    @return aoresult_ok           if init is successful
            other error code      if there is a (communications) error
    @note   The sensor is controlled via OSP, hence the possibility 
            for telegram transmission errors.
    @note   It is allowed to call this function again, to associate this
            driver with a different sensor.
    @note   Sends I2C telegrams, so OSP must be initialized, e.g. via a call
            to aoosp_exec_resetinit(), and the I2C bus must be powered, e.g. 
            via a call to aoosp_exec_i2cpower(). Function aomw_topo_build()
            ensures both.
    @note   Starts the sensor in continuous mode with period of 25ms.
*/
aoresult_t aomw_as7100mi_t::init(uint16_t addr, uint8_t daddr7) {
  aoresult_t result;

  result= begin(addr,daddr7);
  if( result!=aoresult_ok ) return result;
  result= reset();
  if( result!=aoresult_ok ) return result;
  result= conf(); // has default parameters, and we use them
  if( result!=aoresult_ok ) return result;
  result= start();
  if( result!=aoresult_ok ) return result;

  return aoresult_ok;
}


/*!
    @brief  Checks if the AS7100 has data available (in its FIFO). 
    @param  avail
            Out parameter for the number of measurements that is in available
            in the AS7100's FIFO.
    @return aoresult_ok              if successful
            other                    OSP (communication) error or I2C error
    @note   The sensor is controlled via OSP, hence the possibility 
            for telegram transmission errors.
    @note   This routine assumes a AS7100 sensor is associated with this
            instance via `init()` - or via `begin()`.
    @note   The `conf()` called by `init()` configures the AS7100 for 
            continuous measurements. The AS7100 has a FIFO to store all those 
            measurements. This function retrieves the number of elements in 
            the FIFO.
*/
aoresult_t aomw_as7100mi_t::data_avail(int*avail) {
  aoresult_t result;
  uint32_t level;
  
  result= i2cread(AOMW_AS7100MI_RFA_FIFO_LEVEL0,&level,1);
  if( result!=aoresult_ok ) return result;

  *avail= level;
  return aoresult_ok;
}


/*!
    @brief  Reads and returns the data measured by the AS7100 sensor.
    @param  data20
            Out parameter for the retrieved data (20 bits).
    @return aoresult_ok              if successful
            aoresult_dev_wrongval    if data marker is wrong (not OFS)
            other                    OSP (communication) error or I2C error
    @note   The sensor is controlled via OSP, hence the possibility 
            for telegram transmission errors.
    @note   This routine assumes a AS7100 sensor is associated with this
            instance via `init()` - or via `begin()`.
    @note   The `conf()` called by `init()` configures the AS7100 for 
            continuous measurement of OFS data only (it could but doesn't add 
            e.g. ambient light or temperature). 
            As a result, one measurement produces one data point: a 20-bit 
            OFS measurement.
    @note   Precondition for calling this function is data is available, 
            see `data_avail()`.
*/
aoresult_t aomw_as7100mi_t::data_get(int*data20) {
  aoresult_t result;
  uint32_t data;
  
  result= i2cread(AOMW_AS7100MI_RFC_FIFO0,&data,3);
  if( result!=aoresult_ok ) return result;

  *data20= data >> 4;   // remove 4-bit marker
  int marker= data & 7; // discard block marker, only take data marker
  if( marker!=1 ) return aoresult_dev_wrongval;
  
  return aoresult_ok;
}


aoresult_t aomw_as7100mi_t::statussat_get(uint8_t *sat) {
  aoresult_t result;
  uint32_t buf;
  
  result= i2cread(AOMW_AS7100MI_RF7_STATUS_SAT,&buf,1);
  if( result!=aoresult_ok ) return result;

  *sat= buf;
  return aoresult_ok;
}


// === Discovery ===============================================================


/*!
    @brief  Tests if an AS7100 OFS sensor with address raddr7 is connected to
            the I2C bus of OSP node (SAID) with address `addr`.
    @param  addr
            The OSP address of a SAID with an I2C bridge.
    @param  daddr7
            The 7-bits I2C address of the AS7100.
    @return aoresult_ok              if sensor is present and has correct ID
            aoresult_dev_wrongval    if sensor has wrong device ID
            aoresult_dev_noi2cdev    if sensor is not found on the I2C bus of addr
            aoresult_dev_noi2cbridge if SAID at addr has no I2C bridge
            other                    OSP (communication) errors
    @note   The sensor is controlled via OSP, hence the possibility 
            for telegram transmission errors.
    @note   Sends I2C telegrams, so OSP must be initialized, e.g. via a call
            to aoosp_exec_resetinit(), and the I2C bus must be powered, e.g. 
            via a call to aoosp_exec_i2cpower(). Function aomw_topo_build()
            ensures both.
*/
aoresult_t aomw_as7100mi_present(uint16_t addr, uint8_t daddr7 ) {
  // Check if addr has I2C bridge
  int        enable;
  aoresult_t result;
  result= aoosp_exec_i2cenable_get(addr, &enable); 
  if( result!=aoresult_ok ) return result;
  if( !enable ) return aoresult_dev_noi2cbridge;
  
  // Check SILICON ID (not REVISION, they differ)
  uint8_t id;
  result = aoosp_exec_i2cread8(addr, daddr7, AOMW_AS7100MI_RED_SILICON_ID, &id, 1);
  // diagnostics for first I2C transaction
  if( result==aoresult_dev_i2cnack || result==aoresult_dev_i2ctimeout ) return aoresult_dev_noi2cdev; 
  if( result!=aoresult_ok ) return result;
  if( id!=AOMW_AS7100MI_SILICON_ID ) return aoresult_dev_wrongval;
  
  // Return result
  return aoresult_ok;
}
