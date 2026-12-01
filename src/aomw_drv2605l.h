// aomw_drv2605l.h - driver for the TI DRV2605L haptic driver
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
#ifndef _AOMW_DRV2605L_H_
#define _AOMW_DRV2605L_H_


#include <stdint.h>     // uint16_t
#include <aoresult.h>   // aoresult_t


// I2C address of the haptic driver
#define AOMW_DRV2605L_DADDR7     0x5A


// Wave form id's
#define   AOMW_DRV2605L_WAVEID_STRONGCLICK100      1
#define   AOMW_DRV2605L_WAVEID_SHARPCLICK100       4
#define   AOMW_DRV2605L_WAVEID_SOFTBUMP100         7
#define   AOMW_DRV2605L_WAVEID_DOUBLECLICK100      10
#define   AOMW_DRV2605L_WAVEID_TRIPLECLICK100      12
#define   AOMW_DRV2605L_WAVEID_STRONGBUZZ100       14 
#define   AOMW_DRV2605L_WAVEID_STRONGCLICKA100     17
#define   AOMW_DRV2605L_WAVEID_SHARPTICK100        24
#define   AOMW_DRV2605L_WAVEID_SHORTDOUBLECLICK100 27
#define   AOMW_DRV2605L_WAVEID_SHORTDOUBLETICK100  34
#define   AOMW_DRV2605L_WAVEID_BUZZ1X100           47
#define   AOMW_DRV2605L_WAVEID_PULSINGSTRONG100    52
#define   AOMW_DRV2605L_WAVEID_PULSINGSHARP100     56
#define   AOMW_DRV2605L_WAVEID_TRANSCLICK100       58
#define   AOMW_DRV2605L_WAVEID_TRANSHUM100         64
#define   AOMW_DRV2605L_WAVEID_TRANSDOWNSHORTSHARP 80
#define   AOMW_DRV2605L_WAVEID_TRANSUPSHORTSHARP   92

#define   AOMW_DRV2605L_WAVEID_MIN                  1
#define   AOMW_DRV2605L_WAVEID_MAX                  123


// Play waveform on haptic driver
aoresult_t aomw_drv2605l_go();
// Configures the waveform to play
aoresult_t aomw_drv2605l_setwaveid(int waveid);


// Tests if an DRV2605L is connected to the I2C bus of OSP node (SAID) with address `addr`.
aoresult_t aomw_drv2605l_present(uint16_t addr);
// Associates this software driver to the DRV2605L connected to the I2C bus of OSP node (SAID) with address `addr`.
aoresult_t aomw_drv2605l_init(uint16_t addr);


#endif

