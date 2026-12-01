// aomw_as7100mi.ino - demonstrates reading the ams-OSRAM AS7100 proximity and optical force sensor (using multi-instance driver) 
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
#include <aospi.h>           // aospi_init()
#include <aoosp.h>           // aoosp_exec_resetinit()
#include <aomw_as7100mi.h>   // aomw_as7100mi_data_get()


/*
DESCRIPTION
This demo initializes an OSP chain, powers the I2C bridge in a SAID and checks 
whether there is an AS7100 optical force sensor - as on the SAIDtouch board. 
If there is, the demo configures the sensor and starts reading and printing 
force levels at a steady pace.

HARDWARE
For now: hooked the ams-OSRAM AS7100 kit with 2mm + 1mm ring + white/black disc 
to SAIDsensor 3V3 I2C interface, see wiring1.jpg and wiring2.jpg.
The demo needs the SAIDtouch board to be connected to the OSP32 board.
In Arduino select board "ESP32S3 Dev Module".

BEHAVIOR
Nothing seen on the OSP chain; check serial out (or even serial plotter,
see screenshot in SerialPlotter.png).

OUTPUT
Welcome to aomw_as7100mi.ino
version: result 0.5.0 spi 1.0.1 osp 0.9.0
spi: init(MCU-B)
osp: init
demo: AS7100 found
demo: init (node=003 last=003)
data:157329 base:157329 ampl:0 force:0
data:157367 base:157331 ampl:38 force:0
data:157370 base:157333 ampl:39 force:0
data:157388 base:157336 ampl:55 force:0
data:157386 base:157338 ampl:50 force:0
data:157374 base:157340 ampl:35 force:0
data:157370 base:157341 ampl:30 force:0
data:159968 base:157344 ampl:2626 force:5
data:162815 base:157350 ampl:5470 force:10
data:164489 base:157357 ampl:7139 force:14
data:167607 base:157367 ampl:10250 force:20
data:175189 base:157385 ampl:17822 force:35
data:185117 base:157412 ampl:27732 force:55
data:203842 base:157459 ampl:46429 force:92
data:233474 base:157535 ampl:76015 force:152
data:267381 base:157645 ampl:109846 force:219
data:301457 base:157789 ampl:143812 force:287
data:341110 base:157972 ampl:183321 force:366
data:234034 base:158048 ampl:76062 force:152
data:22189 base:151255 ampl:-135858 force:0
data:19976 base:144691 ampl:-131279 force:0
data:23238 base:138618 ampl:-121453 force:0
data:20706 base:132723 ampl:-117912 force:0
data:22010 base:127187 ampl:-110712 force:0
data:125339 base:127095 ampl:-1848 force:0
data:311604 base:127279 ampl:184509 force:369
data:337075 base:127489 ampl:209795 force:419
data:307876 base:127669 ampl:180386 force:360
data:276572 base:127818 ampl:148902 force:297
data:237274 base:127928 ampl:109455 force:218
data:197405 base:127997 ampl:69477 force:138
data:164412 base:128034 ampl:36414 force:72
data:155069 base:128061 ampl:27035 force:54
data:154457 base:128087 ampl:26396 force:52
data:153973 base:128113 ampl:25885 force:51
data:153632 base:128139 ampl:25518 force:51
data:153406 base:128164 ampl:25267 force:50
data:153186 base:128189 ampl:25022 force:50
data:152998 base:128214 ampl:24809 force:49
data:152845 base:128238 ampl:24631 force:49
data:152732 base:128263 ampl:24493 force:48
*/


// The address of the SAID that has the I2C bridge
#define ADDR 0x003 // SAIDtouch connected to OSP32. OSP32 has 1 SAID; SAIStouch has two SAIDs; second has I2C bridge


// The driver instance 
aomw_as7100mi_t as7100;


// Lazy way of error handling
#define PRINT_ERROR() do { if( result!=aoresult_ok ) { Serial.printf("ERROR %s\n", aoresult_to_str(result) ); } } while(0)


void demo_init() {
  // (1) Initialize the OSP chain
  aoresult_t result;
  result = aoosp_exec_resetinit(); PRINT_ERROR();

  // (2) Power the I2C bridge in the SAID (checks if SAID has I2C enabled)
  result= aoosp_exec_i2cpower(ADDR); PRINT_ERROR();

  // (3) Check whether there is an AS7100 connected to the SAID
  result= aomw_as7100mi_present(ADDR,AOMW_AS7100MI_DADDR7_SAIDTOUCH); PRINT_ERROR(); 
  Serial.printf("demo: AS7100 found\n");

  // (4) Init the AS7100 sensor using local object
  #if 0
    // Shorthand for 4 steps
    result= as7100.init(ADDR,AOMW_AS7100MI_DADDR7_SAIDTOUCH); PRINT_ERROR(); 
  #else
    result= as7100.begin(ADDR,AOMW_AS7100MI_DADDR7_SAIDTOUCH); PRINT_ERROR(); 
    result= as7100.reset(); PRINT_ERROR(); 
    result= as7100.conf(25000/8,2500/8,15000,1*64); PRINT_ERROR(); 
    result= as7100.start(); PRINT_ERROR(); 
  #endif

  // (5) Feedback
  Serial.printf( "demo: init (node=%03x last=%03x)\n", ADDR, aoosp_exec_resetinit_last() );
}


// Maintain a baseline by applying a low-pass filter.
float baseline;
int  startup=0;
void process(int data) { // Note: raw is 20 bits, int is 32 bits, so 12 bit headroom for mult
  // If no data's yet, pick first data as feed
  if( startup==0 ) { baseline= data; startup++; return; }

  // Update baseline
  #define BASELINE_PERIOD    256
  baseline = ( baseline*(BASELINE_PERIOD-1) + data ) / BASELINE_PERIOD;

  // Wait for some data to be accumulated in baselines before printing output
  if( startup<100 ) { startup++; return; }

  // Determine if there is a press (force!=0) and quantize force of press
  #define THRESHOLD_FORCE   1000
  int amplitude = data - baseline; 
  int force=  amplitude>=0  ?  amplitude/THRESHOLD_FORCE  :  0; 

  // To see output use Arduino Serial Plotter; for wider graph (longer time), see
  // https://github.com/maarten-pennings/howto/blob/main/arduino2.0-wideplot/arduino2.0-wideplot.md
  Serial.printf("data:%d base:%.0f amp:%d force:%d\n", data, baseline, amplitude, force );
}


void demo_step() {
  int avail;
  aoresult_t result= as7100.data_avail(&avail); PRINT_ERROR();
  if( avail==0 ) { delay(1); return; } // Use pace of sensor

  // Serial.printf("avail:%d ", avail ); 
  // It might be wise to cater for the situation that avail>1.
  // Currently that is solved because the ESP empties the FIFO faster than it gets filled.
  // But there may be some lag.

  int data;
  result= as7100.data_get(&data); PRINT_ERROR();

  process(data);
}


void setup() {
  Serial.begin(115200);
  Serial.printf("\n\nWelcome to aomw_as7100mi.ino\n");
  Serial.printf("version: result %s spi %s osp %s\n", AORESULT_VERSION, AOSPI_VERSION, AOOSP_VERSION );

  aospi_init();
  aoosp_init();

  demo_init();
}


void loop() {
  demo_step();
}

