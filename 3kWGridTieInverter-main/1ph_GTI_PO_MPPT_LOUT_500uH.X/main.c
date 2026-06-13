/**
  Generated main.c file from MPLAB Code Configurator

  @Company
    Microchip Technology Inc.

  @File Name
    main.c

  @Summary
    This is the generated main.c using PIC24 / dsPIC33 / PIC32MM MCUs.

  @Description
    This source file provides main entry point for system initialization and application code development.
    Generation Information :
        Product Revision  :  PIC24 / dsPIC33 / PIC32MM MCUs - 1.171.5
        Device            :  dsPIC33CK64MP105
    The generated drivers are tested against the following:
        Compiler          :  XC16 v2.10
        MPLAB 	          :  MPLAB X v6.05
*/

/*
    (c) 2020 Microchip Technology Inc. and its subsidiaries. You may use this
    software and any derivatives exclusively with Microchip products.

    THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS". NO WARRANTIES, WHETHER
    EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE, INCLUDING ANY IMPLIED
    WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, AND FITNESS FOR A
    PARTICULAR PURPOSE, OR ITS INTERACTION WITH MICROCHIP PRODUCTS, COMBINATION
    WITH ANY OTHER PRODUCTS, OR USE IN ANY APPLICATION.

    IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE,
    INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND
    WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS
    BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE FORESEEABLE. TO THE
    FULLEST EXTENT ALLOWED BY LAW, MICROCHIP'S TOTAL LIABILITY ON ALL CLAIMS IN
    ANY WAY RELATED TO THIS SOFTWARE WILL NOT EXCEED THE AMOUNT OF FEES, IF ANY,
    THAT YOU HAVE PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE.

    MICROCHIP PROVIDES THIS SOFTWARE CONDITIONALLY UPON YOUR ACCEPTANCE OF THESE
    TERMS.
*/

/**
  Section: Included Files
*/
#include "xc.h"
#include "mcc_generated_files/system.h"
#include <stdio.h>
#include "lcdstrings.h"
#include "global_variables.h"
#include "flags.h"
#include "smpslib.h"
#include "boost_pid.h"
#include "pvComp.h"

void intitalize_parameters();
void line_freq_check();
void zcd_band_detect();
void chcek_boost_ok();
void waiting_period();
void fault_check();
void run_polarity_check();
void solar_status_check();
void mains_status_check();
void run_current_loop();
void calc_boostvolt();
void boost_ramp_up();
void current_ramp_up();
void run_test_loop();
void run_mppt_loop();
void reset_boost();
void setpwm_check();
void system_cut_off();
void get_adc_averages();
void run_boost_loop();
void run_mppt_reset();
void find_dcoffset();
void UART1_Send16bit(uint16_t );
void run_energy_meter();
void check_rcd_fault();
void check_insulation();
void check_temperature();
void check_keypad();
void safety_faults_check();

#include "lcdlib.h"
int main(void)
{
    // initialize the device
    SYSTEM_Initialize();
    lcd_init();
    _LATB13 = 0;    
    _LATB15 = 0;
    while (1)
    {
        if(flags.fault)
        {
        if(flags.overcurrent)    
        printf1(str14,100);  
        if(flags.quickmainsfail)
        printf1(str29,100);      
        if(flags.freqfail)   
        printf1(str30,100); 
        if(flags.quicksolarfail)
        printf1(str28,100); 
        if(flags.rcdffail)
        printf1(str32,100);     
        if(flags.imsulationfail)   
        printf1(str33,100); 
        if(flags.overtemperaturefail)
        printf1(str34,100);         
        }
        else
        {    
        lcd_init();
        printf1(str1,100);
        printf2(str2,1);
        if(!flags.mainsready)
        {
        printf1(str29,100);
        printf2(str2,1);    
        }
        else
        {    
        lcd_init();
        printf1(str1,100);
        printf2(str3,0);
        lcd_init();
        printf1(str1,100);
        printf2(str24,10);
        }
        if(!flags.solarok)
        {
        printf1(str28,100);
        printf2(str3,0);      
        }    
        if(!flags.onflag)
        {    
        lcd_init();    
        printf1(str21,100);
        printf2(str22,7); 
      //  lcd_init();
      //  printf1(str21,100);
      //  printf2(str23,9);
        }
        else
        {
        lcd_init();
        printf1(str1,100);
        printf2(str5,2);
        lcd_init();
        printf1(str1,100);
        printf2(str4,3); 
        lcd_init();
        printf1(str1,100);
        printf2(str25,13);
    //    lcd_init();
    //    printf1(str1,100);
    //    printf2(str31,12);
        lcd_init();
        printf1(str1,100);
        printf2(str26,14);
        lcd_init();
        printf1(str1,100);
        printf2(str27,15); 
        }    
        }

    }
    return 1; 
}
/**
 End of File
*/

void __attribute__ ( ( interrupt, no_auto_psv ) ) _PWM4Interrupt (  )
{

    IFS4bits.PWM4IF = 0; 
    
    counter++;
 
    if(counter==500)
    { 
    counter = 0;
    find_dcoffset();
    intitalize_parameters();
    solar_status_check();
    mains_status_check();
    setpwm_check();
    boost_ramp_up();
    calc_boostvolt();
    current_ramp_up();
    run_energy_meter();
    safety_faults_check();
    coretemp = ADCBUF19;
    }  
    else
    {
    fault_check();
    line_freq_check();
    get_adc_averages();    
    }    
}

void __attribute__ ( ( interrupt, no_auto_psv ) ) _T1Interrupt (  )
{
    IFS0bits.T1IF = 0;
    static int dec=0;
    if(dec--<1)
    {
    if(mainDelay!=0)
    mainDelay--;
    dec = 1;
    }
    lcdtmr++;
    uarttmr++;
    if(uarttmr>100)
    {
    uarttmr = 0;    
    uartsentcnt++;
    if(uartsentcnt==1)
    UART1_Send16bit(65440); // HEX = FFA0 Start 
    if(uartsentcnt==2)    
    UART1_Send16bit(mains_volt);
    if(uartsentcnt==3)
    UART1_Send16bit(freq_cnt);    
    if(uartsentcnt==4) 
    UART1_Send16bit(output_amp);    
    if(uartsentcnt==5) 
    UART1_Send16bit(solar_volt);    
    if(uartsentcnt==6) 
    UART1_Send16bit(boost_volt);    
    if(uartsentcnt==7) 
    UART1_Send16bit(solar_amps);   
    if(uartsentcnt==8) 
    UART1_Send16bit(pwr_instatnt); 
    if(uartsentcnt==9) 
    UART1_Send16bit(daily_unit); 
    if(uartsentcnt==10) 
    UART1_Send16bit(total_unit); 
    if(uartsentcnt>20)
    uartsentcnt = 0;    
    }
    slowcounter++;
    if(slowcounter==200)
    {
    check_rcd_fault();
    check_insulation(); 
    check_temperature();
    check_keypad();
    slowcounter = 0;
    }
    else
    {
    insulationadc_avg += ADCBUF5;
    rcdctadc_pk = 2145 - ADCBUF18;  // 3078
    if(rcdctadc_pk<0)
    rcdctadc_pk =  ADCBUF18 - 2145;   //3078
    rcdctadc_avg += rcdctadc_pk;
    tempsnsradc_avg  += ADCBUF0;
    keypadadc_avg += ADCBUF9;    
    }    
}

void UART1_Send16bit(uint16_t send_data)
{
    while(U1STAHbits.UTXBF == 1)
    {
        
    }

 //   U1TXREG = send_data;    // Write the data byte to the USART.
    
    U1TXREG = send_data>>8;    // Write the data byte to the USART.
    U1TXREG = send_data & 0xFF;    // Write the data byte to the USART.
}

void intitalize_parameters()
{
if((flags.solarok)&&(flags.mainsready))
{    
notrap+=5;
if(flags.onflag)
notrap+=5;    
}
else
notrap++;    
if(notrap==100)
{
_LATD8 = 1;
_LATD10 = 1;
}
if(notrap==200)
{
_LATD8 = 0; 
_LATD10 = 0;
notrap = 0;
}  
if(flags.intialparm)
return;  
_LATB13 = 0;    
_LATB15 = 0;
mains_low_cut  = 170; //170
mains_high_cut = 270; //270
freq_lo_lim    = 475; // 49.0 Hz
freq_up_lim    = 525; // 51.0 Hz
set_boost_volt = 420;  //400 
set_boost_ovlo = 450;  //450
set_boost_uvlo = 380;  //360
solarAmp_limit = 150;
outputAmp_lim  = 130;
set_v_rcofv = 15;
solar_min = 80; 
solar_max = 450;
dcoffset = 2048;
dcoffset_in = 2980;
mppt_rst_time = 30; //30minutes
rocf_lim = 5;
flags.intialparm = 1;
}

void get_adc_averages()
{
pvinv =  ADCBUF4;
boostfb = ADCBUF1;
pvina = ADCBUF16;
acinv = ADCBUF8;
acouta = ADCBUF13;
acoutaref = ADCBUF14;

solar_volt_avg += pvinv; //get_adc_solar_volt
boost_volt_avg += boostfb; //get_adc_boost_volt
solar_amps_avg += pvina; //get_pv_amps
if(!flags.solarok)
{    
dc_offset_avg  += acoutaref; //get_ct_amps_ref
dcoffset_in_avg += pvina;
}
vac_pk = acinv-2048; //get_mains_volt
if(vac_pk<0)
vac_pk = 2048 - acinv; //get_mains_volt 
mains_volt_avg += vac_pk;
ipk_adc = acouta-dcoffset; //get_ct_amps  // 2070
if(ipk_adc<0)
ipk_adc = dcoffset-acouta; //get_ct_amps   // 2080
if(ipk_adc<25)
ipk_adc = 10;    
output_amp_avg += ipk_adc;
zcd_band_detect();
run_polarity_check();
if(flags.clampon)
active_clamp_on();
run_current_loop();
}

void find_dcoffset()
{
if(flags.solarok)
return;    
dcoffset = __builtin_divud(dc_offset_avg,501);
dc_offset_avg = 0;  
dcoffset_in = __builtin_divud(dcoffset_in_avg,501);
dcoffset_in_avg = 0;
}

void fault_check()
{
if(!flags.modulate)
return;    
if((ipk_adc>1800)||( _RA3==0))
{   
system_cut_off();   
flags.fault = 1;
flags.overcurrent = 1;
}   
}

void line_freq_check()
{  
if( _RC6==1)
{
if(neg_cnt!=0)    
freq_cnt = neg_cnt;     
neg_cnt = 0;
pos_cnt++;
}
else
{
if(pos_cnt!=0)    
freq_cnt = pos_cnt;    
pos_cnt = 0;
neg_cnt++;
}

if(pos_cnt>(freq_up_lim+10))
{
if(pos_cnt!=0)    
freq_cnt = pos_cnt;    
pos_cnt = 0;
}
if(neg_cnt>(freq_up_lim+10))
{
if(neg_cnt!=0)     
freq_cnt = neg_cnt;     
neg_cnt = 0;  
}



if((freq_cnt>freq_lo_lim)&&(freq_cnt<freq_up_lim))
{
if(!flags.freqok)    
freqchkdly++;
if(freqchkdly>100)
{    
flags.freqok = 1;
freqchkdly = 0;
}
}
else
{ 
flags.freqok = 0;    
freqchkdly = 0;   
if(flags.modulate)
{    
system_cut_off();
flags.fault = 1;
flags.freqfail = 1;
}
}

if(flags.onflag)
{
rocf = prev_freq - freq_cnt;
if(rocf<0)
rocf = freq_cnt - prev_freq;
if(rocf>rocf_lim)                   // signed int rocf, rocf_lim = 5;
{
system_cut_off();
flags.fault = 1;
flags.freqfail = 1;    
}
}    

prev_freq = freq_cnt;

}

void run_polarity_check()
{
if(!flags.boostok)
return; 
run_pll();
}  

void calc_boostvolt()
{
boost_volt = __builtin_divud(boost_volt_avg,500);
boost_volt = boost_volt>>3;
boost_volt_avg = 0;
if(boost_volt>set_boost_ovlo)
{    
reset_boost_parm();
}
else
{    
run_boost_loop();
}
}

void boost_ramp_up()
{
if(!flags.setpwm)
return;
if(flags.onflag)
return;    

if(!flags.boostrampstart)
booststartdly++;
if(booststartdly>100)
{
booststartdly = 0;    
flags.boostrampstart = 1; 
//_LATC3 = 1;                   // Input relay ON
} 

if(!flags.boostrampstart)
return;    
   
if(!flags.boostrampend)
{    
if(boost_v_ref<set_boost_volt)         // 400V
{    
boost_v_ref++;
}
else
{    
flags.boostrampend = 1;
}
}

if(!flags.boostrampend)
return;   

//if(!flags.boostok)  // PWM test
//flags.boostok = 1;


if(!flags.boostok)
{
boostloopcount++;
if(boostloopcount>50)
{    
if(boost_volt>set_boost_uvlo) 
{    
flags.boostok = 1;
}
else
{    
flags.boostok = 0;
reset_boost();
}
boostloopcount = 0;
}
}

//return;    //--- To test boost 

if(flags.boostok)
{       
boostrampdly++;   
if(boostrampdly==100)
{    
_LATC0 = 1;                  // Output relay1 ON
}
if(boostrampdly==300)
{    
_LATA1 = 1;                  // Output relay2 ON
}
if(boostrampdly==500) 
{    
flags.clampon = 1; 
_LATC5 = 1;                  // Cooling FAN ON
}
if(boostrampdly>1000)
{    
flags.onflag = 1;
boostrampdly = 0;
notrap = 0;
}
} 

}

void reset_boost()
{
flags.boostrampstart = 0;    
flags.boostrampend = 0; 
flags.boostok = 0;
boost_v_ref = 0;
reset_boost_parm();
}

void solar_status_check()
{
solar_volt = __builtin_divud(solar_volt_avg,3900); 
solar_volt_avg = 0; 
solar_amps = solar_amps_avg>>9;
solar_amps = dcoffset_in-solar_amps;
if(solar_amps<0)
solar_amps = 0; 
solar_amps = solar_amps>>4;  
solar_amps_avg = 0;
if((solar_volt>solar_min)&&(solar_volt<solar_max))         /// > 200V
{
if(!flags.solarok)    
solardly++;
if(solardly>500)
{    
flags.solarok = 1;
solardly = 0;
solarlowdly = 0;
solarhidly = 0;
notrap = 0;   
}
}
if(solar_volt>solar_max)
{
solardly = 0;
if(flags.solarok)
solarhidly++;
if(solarhidly>25)
{    
flags.solarok = 0;
if(flags.setpwm)
{    
system_cut_off();
flags.fault = 1;
flags.quicksolarfail = 1;
}
}
} 
if(solar_volt<solar_min)
{
solardly = 0; 
if(flags.solarok)
solarlowdly++;
if(solarlowdly>25)
{
solarlowdly = 0;    
flags.solarok = 0;
if(flags.setpwm)
{    
system_cut_off();
flags.fault = 1;
flags.quicksolarfail = 1;
}
}
} 
}

void mains_status_check()
{   
mains_volt = mains_volt_avg>>6;    // Average of half sine = 0.67 x Vpk 
mains_volt = __builtin_divud(mains_volt,30);
mains_volt_avg = 0; 
v_rcofv = mains_volt_old-mains_volt;
if(v_rcofv<0)
v_rcofv = mains_volt- mains_volt_old;   
if(v_rcofv>set_v_rcofv)  //ROCOV
{    
flags.rocovflt = 1;    
}
else
{
flags.rocovflt = 0;      
}    
mains_volt_old = mains_volt;

output_amp_mpp = output_amp_avg>>10;
output_amp = __builtin_divud(output_amp_mpp,3);
output_amp_avg = 0;

if((mains_volt>mains_low_cut)&&(mains_volt<mains_high_cut)&&(!flags.rocovflt))
{
if(!flags.mainsready)    
mains_ready_count++;
if(mains_ready_count>100)
{
flags.mainsready = 1; 
mains_ready_count = 0;
}    
}
else
{ 
mains_ready_count = 0;
flags.mainsready = 0;
if(flags.setpwm)
{    
system_cut_off();
flags.fault = 1;
flags.quickmainsfail = 1;
}
}    
}

void run_energy_meter()
{
if(!flags.solarok)
return;    
pwr_instatnt = __builtin_muluu(output_amp,mains_volt); 
pwr_instatnt = __builtin_divud(pwr_instatnt,10);
count1sec++;
if(count1sec>99)
{
count1sec = 0;
count60sec++;
pwravg60sec += pwr_instatnt;
if(count60sec>59)
{
power1minute = __builtin_divud(pwravg60sec,60);
pwravg60sec = 0;
count60sec = 0;
count1min++;
pwravg60min += power1minute;
if(count1min>59)
{
energy_hr = __builtin_divud(pwravg60min,60);
pwravg60min = 0;
count1min = 0;
daily_unit += energy_hr;
total_unit += daily_unit;
energy_hr = 0;
}    
}    
}
}

void setpwm_check()
{
if(flags.fault) 
return;    
if(flags.setpwm)
return;  
startdly++;
startdlydsply = __builtin_divud(startdly,100);
if(startdly>30000)
startdly = 0;    
if((flags.mainsready)&&(flags.solarok)&&(flags.freqok))
{    
set_up_PWM(); 
flags.setpwm = 1;
}
}

void run_boost_loop()
{
xcsmpslib_asm_vc(boost_v_ref,boost_volt); 
if(flags.onflag)
{
if(boost_volt<set_boost_uvlo)
{    
system_cut_off();
flags.fault = 1;
flags.quicksolarfail = 1;
}    
}   
}

void run_current_loop()
{
if(!flags.modulate)
return;
if(flags.fault)
return;     

current_ref = find_current_ref();
current_fb = ipk_adc;
xcsmpslib_asm_cc(current_ref,current_fb,amplitude_inv); //loop execution

}

void current_ramp_up()
{
if(!flags.onflag)
return; 

//run_test_loop();           // Test Loop
run_mppt_loop();           // MPPT Loop

}

void run_test_loop()
{
if(amplitude_inv<200)  
{    
amplitude_inv++; 
flags.modulate = 1;
}    
}

void run_mppt_loop()
{
amplitude_inv = run_mppt_pvComp(solar_amps,solar_volt);
flags.modulate = 1;
run_mppt_reset();
if(amplitude_inv>1050)
amplitude_inv = 1050;
if(amplitude_inv<0)
amplitude_inv = 0;    
}

void run_mppt_reset()
{
resumedly++;
if(resumedly>6000)                // 6000 = 1minute
{
resumedly = 0;    
mpptrstmin++;
if(mpptrstmin>mppt_rst_time)
{
rst_mppt_pvComp();    
amplitude_inv = 0;
mpptrstmin = 0;
}
}    
}

void system_cut_off()
{ 
turn_off_PWM();  
reset_boost();
amplitude_inv = 0;
reset_inv_parm();
boostrampdly = 0;
current_fb = 0;
current_ref = 0;
resumedly = 0;
flags.modulate = 0;
flags.setpwm = 0;
flags.clampon = 0;
flags.onflag = 0;
_LATC0 = 0;  
_LATA1 = 0;
_LATC5 = 0;
}

void check_rcd_fault()
{
rcdctadc = rcdctadc_avg>>8;
rcdctadc_avg = 0; 

if(rcdctadc>150)
{
rcdfaildly++;
if(rcdfaildly>10)
{
flags.rcdffail = 1;
rcdfaildly = 0;
}
}
else
{
rcdfaildly = 0;    
}    
}

void check_insulation()
{
insulationadc = insulationadc_avg>>6;
insulationadc = __builtin_divud(insulationadc,15);
insulationadc_avg = 0;
return;                      // No hardware
if(flags.mainsready)
{    
if((insulationadc>(solar_volt+20))||(insulationadc<(solar_volt-20)))
{    
impzfaildly++;
if(impzfaildly>25)   // 1sec
{
impzfaildly = 0;
flags.imsulationfail = 1;
}    
}
else
{
impzfaildly = 0;    
}    
}
}

void check_temperature()
{
tempsnsradc = tempsnsradc_avg>>8;
tempsnsradc_avg = 0;
if(flags.onflag)
{
if(tempsnsradc<1200)
{    
otpfaildly++;
if(otpfaildly>50)
{ 
otpfaildly = 0;    
flags.overtemperaturefail = 1;
}
}
else
{
otpfaildly = 0;    
}    
}    
}

void check_keypad()
{
keypadadc = keypadadc_avg>>8;
keypadadc_avg = 0;
}

void safety_faults_check()
{
    
if(flags.mainsready) 
{
    
if(flags.rcdffail) 
{
if(flags.setpwm)
{    
system_cut_off();
flags.fault = 1;
}    
}

if(flags.imsulationfail) 
{
if(flags.setpwm)
{    
system_cut_off();
flags.fault = 1;
}    
}

if(flags.overtemperaturefail) 
{
if(flags.setpwm)
{    
system_cut_off();
flags.fault = 1;
}    
}


}
}