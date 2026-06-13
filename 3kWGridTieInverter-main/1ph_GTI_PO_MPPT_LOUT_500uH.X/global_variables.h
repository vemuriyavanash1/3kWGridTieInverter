/* Microchip Technology Inc. and its subsidiaries.  You may use this software 
 * and any derivatives exclusively with Microchip products. 
 * 
 * THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS".  NO WARRANTIES, WHETHER 
 * EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE, INCLUDING ANY IMPLIED 
 * WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, AND FITNESS FOR A 
 * PARTICULAR PURPOSE, OR ITS INTERACTION WITH MICROCHIP PRODUCTS, COMBINATION 
 * WITH ANY OTHER PRODUCTS, OR USE IN ANY APPLICATION. 
 *
 * IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, 
 * INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND 
 * WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS 
 * BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE FORESEEABLE.  TO THE 
 * FULLEST EXTENT ALLOWED BY LAW, MICROCHIP'S TOTAL LIABILITY ON ALL CLAIMS 
 * IN ANY WAY RELATED TO THIS SOFTWARE WILL NOT EXCEED THE AMOUNT OF FEES, IF 
 * ANY, THAT YOU HAVE PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE.
 *
 * MICROCHIP PROVIDES THIS SOFTWARE CONDITIONALLY UPON YOUR ACCEPTANCE OF THESE 
 * TERMS. 
 */

/* 
 * File:   
 * Author: 
 * Comments:
 * Revision history: 
 */

// This is a guard condition so that contents of this file are not included
// more than once.  
#ifndef XC_HEADER_TEMPLATE_H
#define	XC_HEADER_TEMPLATE_H

#include <xc.h> // include processor files - each processor file is guarded.  

// TODO Insert appropriate #include <>

// TODO Insert C++ class definitions if appropriate

// TODO Insert declarations

// Comment a function and leverage automatic documentation with slash star star
/**
    <p><b>Function prototype:</b></p>
  
    <p><b>Summary:</b></p>

    <p><b>Description:</b></p>

    <p><b>Precondition:</b></p>

    <p><b>Parameters:</b></p>

    <p><b>Returns:</b></p>

    <p><b>Example:</b></p>
    <code>
 
    </code>

    <p><b>Remarks:</b></p>
 */
// TODO Insert declarations or function prototypes (right here) to leverage 
// live documentation

#ifdef	__cplusplus
extern "C" {
#endif /* __cplusplus */

    // TODO If C++ is being used, regular C code needs function names to have C 
    // linkage so the functions can be used by the c code. 

#ifdef	__cplusplus
}
#endif /* __cplusplus */

#endif	/* XC_HEADER_TEMPLATE_H */

unsigned int counter,notrap,uarttmr,uartsentcnt;

signed int amplitude_inv;

unsigned long solar_volt_avg,boost_volt_avg,mains_volt_avg,resumedly,solar_amps_avg,output_amp_avg,dc_offset_avg;
unsigned int boostloopcount,solar_volt,boost_volt;
signed int i,solar_amps,output_amp,output_amp_mpp;
unsigned int key,heat,coretemp,dcoffset,shortdly;
signed int boost_duty;
unsigned int boost_v_ref,trackdly;
signed int current_ref,current_fb;
signed int mains_volt,ipk_adc,ipk_adc_dummy,vac_pk,mains_volt_old,v_rcofv;

signed int solar_min,solar_max,solarAmp_limit,outputAmp_lim,set_boost_volt,set_boost_uvlo,set_boost_ovlo,set_v_rcofv;

unsigned int mains_low_cut,mains_high_cut,boostrampdly,booststartdly;
unsigned int freqchkdly,freq_up_lim,freq_lo_lim;
unsigned int startdly,startdlydsply,neg_cnt,pos_cnt,freq_cnt,prev_freq;
signed int rocf,rocf_lim;
unsigned int mains_ready_count,solardly,solarlowdly,solarhidly;
unsigned int pvinv,boostfb,pvina,acinv,acouta,acoutaref,rcdctadc,tempsnsradc,keypadadc;

unsigned count1sec,count60sec,count1min,waittime;
unsigned long pwr_instatnt,power1minute,pwravg60sec,pwravg60min,energy_hr,daily_unit;
unsigned int total_unit;



unsigned long dcoffset_in_avg;
unsigned int dcoffset_in;

unsigned int slowcounter,rcdfaildly,impzfaildly,otpfaildly,mppt_rst_time,mpptrstmin;

unsigned long insulationadc_avg,rcdctadc_avg,tempsnsradc_avg,keypadadc_avg;
signed int rcdctadc_pk,insulationadc;