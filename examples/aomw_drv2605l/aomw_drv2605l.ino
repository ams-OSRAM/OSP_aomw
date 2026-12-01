// aomw_drv2605l.ino - demonstrates triggering the haptic driver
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
#include <aospi.h>
#include <aoosp.h>
#include <aomw_drv2605l.h>


/*
DESCRIPTION
This demo initializes an OSP chain, powers the I2C bridge in a SAID and 
checks whether there is a DRV2605L haptic driver. If there is, the demo 
configures the driver and starts buzzing 16 different wave forms at a 
steady pace of one per 5s.

HARDWARE
The demo needs a board to be connected to the OSP32 board, which has 
a SAID at address 003 with a DRV2605L haptic driver connected to its I2C 
bridge. The SAIDtouch board is a good candidate.
In Arduino select board "ESP32S3 Dev Module".

BEHAVIOR
The haptic actuator connected to the haptic driver should buzz every 
5000 ms. It plays 16 different wave forms.

OUTPUT
Welcome to aomw_drv2605l.ino
version: result 0.7.0 spi 2.1.0 osp 0.11.0
spi: init(MCU-B)
osp: init
demo: init
0: STRONGCLICK100 (1)
1: SHARPCLICK100 (4)
2: SOFTBUMP100 (7)
3: DOUBLECLICK100 (10)
4: TRIPLECLICK100 (12)
5: STRONGBUZZ100 (14)
6: STRONGCLICKA100 (17)
7: SHARPTICK100 (24)
8: SHORTDOUBLECLICK100 (27)
9: SHORTDOUBLETICK100 (34)
10: PULSINGSTRONG100 (52)
11: PULSINGSHARP100 (56)
12: TRANSCLICK100 (58)
13: TRANSHUM100 (64)
14: TRANSDOWNSHORTSHARP (80)
15: TRANSUPSHORTSHARP (92)
0: STRONGCLICK100 (1)
1: SHARPCLICK100 (4)
*/


// The address of the SAID that has the I2C bridge
#define ADDR 0x003 // E.g. middle SAID on SAIDtouch board


// Lazy way of error handling
#define PRINT_ERROR() do { if( result!=aoresult_ok ) { Serial.printf("ERROR %s\n", aoresult_to_str(result) ); } } while(0)


typedef struct wave_s {
  int          waveid;
  const char * wavename;
} wave_t;


static wave_t waves[] = {
  AOMW_DRV2605L_WAVEID_STRONGCLICK100      , "STRONGCLICK100",      
  AOMW_DRV2605L_WAVEID_SHARPCLICK100       , "SHARPCLICK100",      
  AOMW_DRV2605L_WAVEID_SOFTBUMP100         , "SOFTBUMP100",     
  AOMW_DRV2605L_WAVEID_DOUBLECLICK100      , "DOUBLECLICK100",
  AOMW_DRV2605L_WAVEID_TRIPLECLICK100      , "TRIPLECLICK100",    
  AOMW_DRV2605L_WAVEID_STRONGBUZZ100       , "STRONGBUZZ100",     
  AOMW_DRV2605L_WAVEID_STRONGCLICKA100     , "STRONGCLICKA100",
  AOMW_DRV2605L_WAVEID_SHARPTICK100        , "SHARPTICK100",   
  AOMW_DRV2605L_WAVEID_SHORTDOUBLECLICK100 , "SHORTDOUBLECLICK100",
  AOMW_DRV2605L_WAVEID_SHORTDOUBLETICK100  , "SHORTDOUBLETICK100",
  AOMW_DRV2605L_WAVEID_PULSINGSTRONG100    , "PULSINGSTRONG100",
  AOMW_DRV2605L_WAVEID_PULSINGSHARP100     , "PULSINGSHARP100",  
  AOMW_DRV2605L_WAVEID_TRANSCLICK100       , "TRANSCLICK100",   
  AOMW_DRV2605L_WAVEID_TRANSHUM100         , "TRANSHUM100",     
  AOMW_DRV2605L_WAVEID_TRANSDOWNSHORTSHARP , "TRANSDOWNSHORTSHARP",
  AOMW_DRV2605L_WAVEID_TRANSUPSHORTSHARP   , "TRANSUPSHORTSHARP",
};
#define NUMWAVES (sizeof(waves)/sizeof(waves[0]))


void demo_init() {
  aoresult_t result;

  // (1) initialize the OSP chain
  result = aoosp_exec_resetinit(); PRINT_ERROR();

  // (2) check if SAID has I2C bridge
  int enable;
  result= aoosp_exec_i2cenable_get(ADDR, &enable); PRINT_ERROR();
  if( !enable ) result= aoresult_dev_noi2cbridge; PRINT_ERROR();

  // (3) power the I2C bridge in the SAID
  result= aoosp_exec_i2cpower(ADDR); PRINT_ERROR();

  // (4) check whether there is an DRV2605L connected to the SAID
  result= aomw_drv2605l_present(ADDR); PRINT_ERROR();

  // (5) init the DRV2605L haptic driver
  result= aomw_drv2605l_init(ADDR); PRINT_ERROR();

  Serial.printf("demo: init\n");
}


int waveix = 0;


void setup() {
  Serial.begin(115200);
  Serial.printf("\n\nWelcome to aomw_drv2605l.ino\n");
  Serial.printf("version: result %s spi %s osp %s\n", AORESULT_VERSION, AOSPI_VERSION, AOOSP_VERSION );

  aospi_init();
  aoosp_init();

  delay(1000);
  demo_init();
}


void loop() {
  aoresult_t result;
  Serial.printf("%d: %s (%d)\n", waveix, waves[waveix].wavename, waves[waveix].waveid);
  result=  aomw_drv2605l_setwaveid(waves[waveix].waveid); PRINT_ERROR();
  result= aomw_drv2605l_go(); PRINT_ERROR();
  waveix= (waveix+1)%NUMWAVES;
  delay(5000);
}

