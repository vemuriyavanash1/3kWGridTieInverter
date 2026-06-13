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

#include<string.h>

#define LCD_RS    LATBbits.LATB8    
#define LCD_E     LATBbits.LATB9
#define LCD_DB4   LATCbits.LATC10   
#define LCD_DB5   LATCbits.LATC11    
#define LCD_DB6   LATCbits.LATC12    
#define LCD_DB7   LATCbits.LATC13
    
#define LCD_TYPE  2         // 0=5x7, 1=5x10, 2=2 lines  
#define LCD_LINE1_ADDRESS  0x00
#define LCD_LINE2_ADDRESS  0x40 
 
#define LCD_WIDTH  40  
#define LCD_HALF_WIDTH  (LCD_WIDTH/2)

unsigned int mainDelay=0,lcdtmr=0;
int chadj;
unsigned int *value;
unsigned int adj;

void delay_ms(unsigned int delay)
{
    mainDelay = delay;
    while(mainDelay>0);
}

int arr[4];
int j;

char const LCD_INIT_STRING[5] =  
{  
 0x20 | (LCD_TYPE << 2),                   // Func set: 4-bit, 2 lines, 5x8 dots  
 0x28,
 0x0C,                   // Display on  
 0x01,                   // Clear display  
 0x06                    // Increment cursor  
};  

char lcd_xcoord;  
////////////////////////////////////// 

void delay(int i)
{
for(j=0;j<i;j++)
if(j==(i-1))
return;        
}

//////////////////////////////////////
 
void lcd_send_nibble(unsigned char nibble)  
{  
 LCD_DB4 = !!(nibble & 1);

 LCD_DB5 = !!(nibble & 2);   
 
 LCD_DB6 = !!(nibble & 4);  
 
 LCD_DB7 = !!(nibble & 8);     
 LCD_E=1;  
 delay_ms(1);      // __delay32(30); 
 LCD_E=0;   
}  
 
//-----------------------------------  
// Send a byte to the LCD.  
void lcd_send_byte(unsigned char address,unsigned char n)  
{  
LCD_RS=0;  
delay_ms(1); //__delay32(300); 
if(address)  
LCD_RS=1;  
else  
LCD_RS=0;  
delay_ms(1); //__delay32(300); 
LCD_E=0;   
lcd_send_nibble(n >>4);  
lcd_send_nibble(n & 0x0f);
}  
 
//----------------------------  
extern void lcd_init()  
{  
unsigned char i;  
LCD_RS=0;  
LCD_E=0;  
delay_ms(10);   //__delay32(30000);  
for(i=0 ;i < 3; i++)  
{  
lcd_send_nibble(0x03);  
delay_ms(2);   //__delay32(30000); 
}  
lcd_send_nibble(0x02);  
 
for(i=0; i < sizeof(LCD_INIT_STRING); i++) 
{ 
LCD_RS=0; 
delay_ms(2);   //__delay32(30000); 
LCD_E=0; 
lcd_send_nibble(LCD_INIT_STRING[i] >> 4);  
lcd_send_nibble(LCD_INIT_STRING[i] & 0xf);  
delay_ms(2);   //__delay32(30000);  
} 
 
lcd_xcoord = 1;  
}  
//----------------------------  
void lcd_gotoxy(int x,int y)  
{  
char address; 
lcd_xcoord = x;  
address = x- 1;  
if(address >= LCD_HALF_WIDTH)   
address += (LCD_LINE1_ADDRESS - LCD_HALF_WIDTH);   
lcd_send_byte(0, 0x80 | address);    // 1st line
}  
/////////////////////////////////////////////////////
void lcd_gotoxy2(int x,int y)  
{  
char address; 
lcd_xcoord = x;  
address = x- 1;  
if(address >= LCD_HALF_WIDTH)   
address += (LCD_LINE2_ADDRESS - LCD_HALF_WIDTH);   
lcd_send_byte(0, 0xC0 | address);    // 2nd line
} 
 
////////////////////////////////////////////////////

void lcd_putc(char cz) 
{ 
  switch(cz) 
   { 
  case '\f': 
       lcd_send_byte(0,0x01);      // Clear display
       lcdtmr=0; 
  while(lcdtmr<50); 
      lcd_xcoord = LCD_HALF_WIDTH;  
      break; 
 
 
default: 
        lcd_send_byte(1,cz); 
        lcd_xcoord++;  
        if(lcd_xcoord == (LCD_HALF_WIDTH +1))  
        lcd_gotoxy(LCD_HALF_WIDTH +1, 1); 
        break; 
 
} 
  
}  
////////////////////////////////////////// 
void lcd_putc2(char cx) 
{ 
  switch(cx) 
   { 
  case '\f':  
  while(lcdtmr<50); 
      lcd_xcoord = LCD_HALF_WIDTH;  
      break; 
 
 
default: 
        lcd_send_byte(1,cx); 
        lcd_xcoord++;  
        if(lcd_xcoord == (LCD_HALF_WIDTH +1))  
        lcd_gotoxy2(LCD_HALF_WIDTH +1, 1); 
        break; 
 
} 
  
}

////////////////////////////////////////// 
void getDecStr (int *str, int len, int val) 
{ 
int i; 
int c=val; 
for(i=0; i<=len; i++) 
  { 
     
    str[i] = (int)((val%10)+'0'); 
    val/=10; 
 
   } 
if(chadj==1) 
  { 
arr[0]=' '; 
if(arr[1]=='0') 
arr[1]=' '; 
if((arr[2]=='0')&&(c!=10)) 
arr[2]=' '; 
  } 
 str[i-1] = '\0'; 
} 

/////////////////////////////////////////////////////////////////// 
void print_num(int numb) 
{ 
unsigned int tms; 
if((!flags.setup)&&(!flags.fault)) 
tms=2; 
else 
tms=4000; 
lcdtmr=0; 
 
 
while(lcdtmr<tms) 
{ 
if(*value==0) 
{ 
lcd_gotoxy(14,1); 
lcd_putc('0'); 
continue; 
} 
getDecStr(arr,3,*value); 
lcd_gotoxy(13,1); 
lcd_putc(arr[2]);
lcd_putc(arr[1]); 
if((numb==1)||(numb==2))  
lcd_putc('.'); 
lcd_putc(arr[0]);
lcd_putc(' ');
} 
 
 
} 


///////////////////////////////////////////////////////// 
void print_num2(int numb) 
{ 
unsigned int tms; 
if(flags.setup==0) 
tms=2; 
else 
tms=100; 
lcdtmr=0; 
 
 
while(lcdtmr<tms) 
{ 
if(*value==0) 
{ 
lcd_gotoxy2(12,2); 
lcd_putc2('-');      
lcd_putc2('-'); 
lcd_putc2('-');
if(numb==4)
lcd_putc2('-');
continue; 
} 
 
getDecStr(arr,3,*value); 
if((numb==2)||(numb==3)||(numb==11)||(numb==13))
getDecStr(arr,4,*value);    
lcd_gotoxy2(12,2); 
if((numb==2)||(numb==3)||(numb==11)||(numb==13))
lcd_putc2(arr[3]);  
lcd_putc2(arr[2]);
lcd_putc2(arr[1]); 
if((numb==2)||(numb==3)||(numb==10))  
lcd_putc2('.'); 
lcd_putc2(arr[0]);
}

if((!flags.setup)&&(!flags.fault))
delay_ms(20000);

if(flags.setup)
delay_ms(2500);

} 

///////////////////////////////////////////////////////// 
void printf1(const char*str,unsigned int mes) 
{ 
char is=0; 

switch(mes) 
{ 
case 0: 
value=&solar_volt; 
break; 
 
case 1: 
value=&boost_volt;                 
break; 
 
case 2: 
value=&solar_amps;                  
break; 
 
case 3: 
value=&key; 
break; 
 
case 4: 
value=&heat;            
break; 
} 
 
lcd_putc('\f'); 
while (str[is])
    
{ 
lcd_putc(str[is++]); 
} 
 
if(mes==100) 
goto end; 
 
if(mes>7) 
value=&adj;  
print_num(mes); 
return;  
end: 
lcdtmr=0; 
if((!flags.setup)&&(!flags.fault)) 
while(lcdtmr<2); 
else 
while(lcdtmr<5000); //4000;
}
///////////////////////////////////////////////////////// 
void printf2(const char*str,unsigned int mes) 
{ 
char is=0; 

switch(mes) 
{ 
case 0: 
value=&mains_volt; 
break; 
 
case 1: 
value=&solar_volt;                  
break; 
 
case 2: 
value=&solar_amps;              
break; 

case 3: 
value=&output_amp; 
break; 
 
case 4: 
value=&boost_volt;             
break; 

case 5: 
value=&heat;                
break;

case 6: 
value=&key;                
break;

case 7: 
value=&startdlydsply;                
break;

case 8: 
value=&coretemp;                
break;

case 9: 
value=&dcoffset;                
break;

case 10: 
value=&freq_cnt;                
break;

case 11:
value=&insulationadc;
break;

case 12:
value=&tempsnsradc;
break;

case 13:
value=&pwr_instatnt;
break;

case 14:
value=&daily_unit;
break;

case 15:
value=&total_unit;
break;

} 
 
lcd_putc2('\f'); 
while (str[is])
    
{ 
lcd_putc2(str[is++]); 
} 
 
if(mes==100) 
goto end; 
 
if(mes>30) 
value=&adj;  
print_num2(mes); 
return;  
end: 
lcdtmr=0; 
if((!flags.setup)&&(!flags.fault)) 
while(lcdtmr<2); 
else 
while(lcdtmr<6000); 
}

//////////////////////////////////////////////////////////////////////////////////