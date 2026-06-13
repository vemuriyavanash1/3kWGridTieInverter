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

char str1[21] ="  GRID-TIE-INV      ";  
char str2[21] =" SOLAR  V:          "; 
char str3[21] =" MAINS  V:          "; 
char str4[21] =" OUTPUT A:          ";
char str5[21] =" SOLAR  A:          "; 
char str6[21] =" BOOST  V:          ";
char str7[21] =" HEAT DgC:          ";
char str8[21] =" SYS SWITCH OFF     ";   
char str9[21] =" SYS SWITCH ON      ";         
char str10[21]=" TRIP:OVER-LOAD     ";   
char str11[21]=" TRIP:LOW-SOLAR     ";  
char str12[21]=" TRIP:LOW-MAINS     ";
char str13[21]=" TRIP:HI-MAINS      ";
char str14[21]="  OVER CURRENT      ";     
char str15[21]=" FAULT:NTC OPEN!    ";  
char str16[21]=" FAULT:OVER HEAT    ";
char str18[21]=" TECHNICAL          ";
char str19[21]=" SYSTEM MENU        ";
char str20[21]=" DATA SAVING...     ";
char str21[21]=" SYSTEM WAITING     ";
char str22[21]=" SECONDS :          ";
char str23[21]=" TEST VAL:          ";
char str24[21]=" FREQ Hz :          "; 
char str25[21]=" POWER W :          "; 
char str26[21]=" E TODAY :          "; 
char str27[21]=" UNIT    :          "; 
char str28[21]="   LOW SUNLIGHT     "; 
char str29[21]="     NO MAINS       "; 
char str30[21]="   FREQ FAULT       "; 
char str31[21]=" HEAT DGC:          ";
char str32[21]="   RCD FAULT        "; 
char str33[21]="   IMPZ FAULT       "; 
char str34[21]="    OTP FAULT       "; 