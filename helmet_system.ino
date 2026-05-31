#include <Wire.h> 
#include <LiquidCrystal_I2C.h> 
#include <SoftwareSerial.h> 
#include <Wire.h>   
#include "DHT.h"     
DHT dht(4, DHT11);  
float     
t;    
float     
h;  
boolean gbGasFlag = 1; 
boolean gbTempFlag = 1; 
boolean gbHFallFlag = 1; 
boolean gbVFallFlag = 1; 
#define  DELAY   1000 
// Set the LCD address to 0x27 for a 16 chars and 2 line display 
LiquidCrystal_I2C lcd(0x27, 16, 2); 
#define     LINE1_ADDR                
#define     LINE2_ADDR                
0 
1 
/****************    Modem ************************/ 
SoftwareSerial SIM808(10, 11); 
boolean gbMGMT1_Flag = 1; 
boolean gbMGMT2_Flag = 1; 
boolean gbMGMT3_Flag = 1; 
#define    MGMTNum1   "+917259675302"    //9916626160 
#define    MGMTNum2   "+919741077050"   
#define    MGMTNum3   "+917624884988"   
#define    MGMTNum4   "+918431873025"   
boolean gbok_flag = 0; 
boolean gbCmti_flag = 0; 
#define DEBUG true 
String response = ""; 
unsigned char StringPos = 0; 
//unsigned char ucCount = 0; 
/*****************************************************/ 
#define GASD       
5 
#define FALL       
#define TEMP       
#define X     A0 
#define Y     A1 
#define Z     
A2 
int XsensorValue; 
int YsensorValue; 
int ZsensorValue; 
#define GAS  A3 
int GasValue; 
6 
7 
enum Thread_State 
{ 
INIT_LCD = 0, 
MODEM_CHECK, 
SIM_CHECK, 
SIM_CSQ, 
CHECK_SIM_REG, 
MODEM_INIT,   
GPS_CHECK, 
MAIN_THREAD 
}; 
static unsigned char  sUcThreadstate = INIT_LCD; 
#define     ON      0 
#define     OFF     1 
void setup() 
{ 
Serial.begin(9600); 
SIM808.begin(9600); 
delay(100);  
  dht.begin();   
  lcd.begin(); 
   pinMode(GASD, OUTPUT); 
  pinMode(TEMP, OUTPUT); 
  pinMode(FALL, OUTPUT);   
  digitalWrite(GASD, HIGH); 
  digitalWrite(TEMP, HIGH); 
  digitalWrite(FALL, HIGH);   
 lcd.backlight(); 
  lcd.setCursor(0, 0); 
  lcd.print("Smart"); 
  lcd.setCursor(0, 1); 
  lcd.print("Helmet");  
} 
void loop() 
{ 
      switch (sUcThreadstate) 
      { 
        case INIT_LCD: 
                  Prep_lcd_Write_Data("Smart ", LINE1_ADDR, "Helmet", LINE2_ADDR); 
              delay(500);               
              sUcThreadstate = MODEM_CHECK; 
              break; 
          case MODEM_CHECK: 
               check_Modem(); 
              sUcThreadstate =  SIM_CHECK; 
              break; 
    case SIM_CHECK:         
                     check_SIM(); 
              sUcThreadstate = SIM_CSQ; 
              break; 
              case SIM_CSQ:         
             check_CSQ(); 
              sUcThreadstate = CHECK_SIM_REG; 
              break; 
              case CHECK_SIM_REG: 
             check_SIM_reg(); 
              sUcThreadstate = MODEM_INIT; 
              break; 
    case MODEM_INIT: 
             Prep_lcd_Write_Data("Modem init", LINE1_ADDR, "Please Wait", LINE2_ADDR); 
              sendData("AT+CSMP=17,167,0,0", 500, DEBUG); // set this parameter if empty SMS received 
              sendData("AT+CMGF=1", 500, DEBUG); 
              sendData("AT+CNMI=2,1,2,1,0", 1000, DEBUG); 
              sendData("AT&W", 500, DEBUG); 
            Sms_CommandToModem("All is Well",1);    
           Prep_lcd_Write_Data("Smart ", LINE1_ADDR, "Helmet", LINE2_ADDR); 
              delay(200);               
              response = "";             
              sUcThreadstate = MAIN_THREAD; 
              break; 
case MAIN_THREAD: 
                  h = dht.readHumidity(); 
                  t = dht.readTemperature(); 
                  XsensorValue = analogRead(X); 
                  YsensorValue = analogRead(Y); 
                  ZsensorValue = analogRead(Z); 
                  GasValue  = analogRead(GAS); 
                  int GSVal = map(GasValue, 0, 1024, 0, 100); 
                  int XVal = map(XsensorValue, 0, 1024, 0, 100); 
                  int YVal = map(YsensorValue, 0, 1024, 0, 100); 
                  int ZVal = map(ZsensorValue, 0, 1024, 0, 100);    
                  lcd.clear(); 
                  lcd.setCursor(0, 0);  
                  lcd.print("T:"); lcd.print(t);  lcd.print(" "); 
                  lcd.print("H:"); lcd.print(h);   lcd.print(" "); 
                  lcd.setCursor(0, 1);  
                  lcd.print("X:"); lcd.print(XVal);  lcd.print(" "); 
                  lcd.print("Y:"); lcd.print(YVal);  lcd.print(" ");  
                  lcd.print("G:"); lcd.print(GSVal);   
                  if(GSVal >= 30) 
                  { 
                      digitalWrite(GASD, LOW);      
                      delay(DELAY); 
                      digitalWrite(GASD, HIGH);  
                      if(gbGasFlag) 
                      { 
                        gbGasFlag = 0; 
                        Sms_CommandToModem("Gas Detected",2);    
                      } 
                  } 
                  else 
                  { 
                       gbGasFlag = 1; 
                  } 
                  if( (XVal <= 30) ||  (XVal >= 45)) 
                  { 
                  digitalWrite(FALL, LOW);      
                  delay(DELAY); 
                  digitalWrite(FALL, HIGH); 
                  if(gbHFallFlag) 
                      { 
                        gbHFallFlag = 0; 
                        Sms_CommandToModem("Person Fall Detected",4);    
                      } 
                  } 
                  else 
                  { 
                       gbHFallFlag = 1;  
                  } 
                  if( (YVal >= 45) || (YVal <= 33) ) 
                  { 
                      digitalWrite(FALL, LOW);      
                      delay(DELAY); 
                      digitalWrite(FALL, HIGH);  
                      if(gbVFallFlag) 
                      { 
                        gbVFallFlag = 0; 
                        Sms_CommandToModem("Person Fall Detected",4);    
                      } 
                  } 
                  else 
                  { 
                       gbVFallFlag = 1; 
                  } 
                  if(t >= 35) 
                  { 
                      digitalWrite(TEMP, LOW);      
                      delay(DELAY); 
                      digitalWrite(TEMP, HIGH);  
                      if(gbTempFlag) 
                      { 
                        gbTempFlag =0; 
                        Sms_CommandToModem("Temp is High",3);    
                      } 
                  } 
                  else 
                  { 
                    gbTempFlag = 1; 
                  } 
                  delay(100);                                    
                  break;              
      }///Switch 
} 
void Prep_lcd_Write_Data(char *line1, unsigned char Line1Addr,   char *line2, unsigned char Line2Addr) 
{ 
  lcd.clear(); 
  lcd.setCursor(0, Line1Addr); 
  lcd.print(line1); 
  lcd.setCursor(0, Line2Addr); 
  lcd.print(line2); 
  delay(1000); 
} 
void check_Modem(void) 
{ 
  gbok_flag = 0; 
  unsigned char ucCount = 0; 
  while (1) 
  { 
    Prep_lcd_Write_Data("Modem Checking", LINE1_ADDR, "Please Wait...", LINE2_ADDR); 
    sendData("AT", 1000, DEBUG); 
    Prep_lcd_Write_Data("AT...", LINE1_ADDR, &response[0], LINE2_ADDR); 
    gbok_flag = mystr_recdchar_ncmp("OK"); 
    if (gbok_flag) 
    { 
      Prep_lcd_Write_Data("Modem init", LINE1_ADDR, "Success", LINE2_ADDR); 
      break; 
    } 
    else 
    { 
      ucCount++; 
      if (ucCount == 3) 
      { 
        Prep_lcd_Write_Data("Modem init", LINE1_ADDR, "Fail", LINE2_ADDR); 
        delay(1000); 
        while (1); 
      } 
    } 
  } 
} 
void check_SIM(void) 
{ 
  gbok_flag = 0; 
  unsigned char ucCount = 0; 
  while (1) 
  { 
    Prep_lcd_Write_Data("SIM Insert", LINE1_ADDR, "Checking...", LINE2_ADDR); 
    sendData("AT+CPIN?", 1000, DEBUG); 
    Prep_lcd_Write_Data("AT+CPIN?", LINE1_ADDR, &response[9], LINE2_ADDR); 
    gbok_flag = mystr_recdchar_ncmp("READY"); 
    if (gbok_flag) 
    { 
      Prep_lcd_Write_Data("SIM Insert", LINE1_ADDR, "Success", LINE2_ADDR); 
      break; 
    } 
    else 
    { 
      ucCount++; 
      if (ucCount == 3) 
      { 
        Prep_lcd_Write_Data("INSERT SIM", LINE1_ADDR, "Card", LINE2_ADDR); 
        while (1); 
      } 
    } 
  } 
} 
void check_SIM_reg(void) 
{ 
  gbok_flag = 0; 
  unsigned char ucCount = 0; 
  while (1) 
  { 
    Prep_lcd_Write_Data("SIM Register", LINE1_ADDR, "Checking...", LINE2_ADDR); 
    sendData("AT+CREG?", 1000, DEBUG); 
    Prep_lcd_Write_Data("AT+CREG?", LINE1_ADDR, &response[9], LINE2_ADDR); 
    gbok_flag = mystr_recdchar_ncmp("+CREG: 0,1"); 
    if (!gbok_flag) 
      gbok_flag = mystr_recdchar_ncmp("+CREG: 0,5"); 
    if (gbok_flag) 
    { 
      Prep_lcd_Write_Data("SIM Registration", LINE1_ADDR, "Success", LINE2_ADDR); 
      break; 
    } 
    else 
    { 
      ucCount++; 
      if (ucCount == 10) 
      { 
        Prep_lcd_Write_Data("SIM Registration", LINE1_ADDR, "Fail", LINE2_ADDR); 
        while (1); 
      } 
    } 
  } 
} 
void check_CSQ(void) 
{ 
  Prep_lcd_Write_Data("Signal Strength", LINE1_ADDR, "Checking...", LINE2_ADDR); 
  sendData("AT+CSQ", 1000, DEBUG); 
  Prep_lcd_Write_Data("AT+CSQ", LINE1_ADDR, &response[7], LINE2_ADDR); 
  delay(2000);     
} 
boolean mystr_recdchar_ncmp(unsigned char *chkString) 
{ 
  int l, i, j; 
  for (l = 0; chkString[l] != '\0'; l++); 
  for (i = 0, j = 0; response[i] != '\0' && chkString[j] != '\0'; i++) 
  { 
    if (response[i] == chkString[j]) 
    { 
      j++; 
    } 
    else 
    { 
      j = 0; 
    } 
  } 
  if (j == l) 
  { 
    StringPos = (i + j) - (2 * l); 
    return (1); 
  } 
  else 
  { 
    return (0); 
  } 
} 
//Send the SMS w.r.t the MGMT 
void Sms_CommandToModem(unsigned char *s1, unsigned char ucIndex) 
{ 
  delay(200); 
  if (ucIndex == 1) 
  { 
    Prep_lcd_Write_Data("Sending SMS", LINE1_ADDR, &MGMTNum1[0], LINE2_ADDR); 
    SIM808.print("AT+CMGS=\""); 
    SIM808.print(MGMTNum1); 
    SIM808.println("\""); 
  } 
  else  if (ucIndex == 2) 
  { 
    Prep_lcd_Write_Data("Sending SMS", LINE1_ADDR, &MGMTNum2[0], LINE2_ADDR); 
    SIM808.print("AT+CMGS=\""); 
    SIM808.print(MGMTNum2); 
    SIM808.println("\""); 
  } 
  else  if (ucIndex == 3) 
  { 
    Prep_lcd_Write_Data("Sending SMS", LINE1_ADDR, &MGMTNum3[0], LINE2_ADDR); 
    SIM808.print("AT+CMGS=\""); 
    SIM808.print(MGMTNum3); 
    SIM808.println("\""); 
  } 
   else  if (ucIndex == 4) 
  { 
    Prep_lcd_Write_Data("Sending SMS", LINE1_ADDR, &MGMTNum4[0], LINE2_ADDR); 
    SIM808.print("AT+CMGS=\""); 
    SIM808.print(MGMTNum4); 
    SIM808.println("\""); 
  } 
  delay(300); 
  while (*s1 != '\0')   //Send the characters  from string s till NULL present 
  { 
    SIM808.print((char)*s1); 
    delay(5); 
    s1++; 
  } 
  SIM808.print("\r"); 
  SIM808.print("\n");    
  SIM808.print((char)26); // 0X1A 
  delay(200); 
  SIM808.println(); 
  gbok_flag  = 0; 
  response = ""; 
  while (1) 
  { 
    while (SIM808.available()) 
    { 
      char c = SIM808.read(); 
      response += c; 
      gbok_flag = mystr_recdchar_ncmp("OK"); 
      if (!gbok_flag) 
        gbok_flag = mystr_recdchar_ncmp("ERROR"); 
      if (gbok_flag) 
        break; 
    } 
    if (gbok_flag) 
      break; 
  } 
  if (mystr_recdchar_ncmp("OK" )) 
    Prep_lcd_Write_Data("Message Sent    ", LINE1_ADDR, "Successfully    ", LINE2_ADDR); 
  else if (mystr_recdchar_ncmp("ERROR" )) 
    Prep_lcd_Write_Data("Message Sending", LINE1_ADDR,  "Failed          ", LINE2_ADDR); 
  SIM808.flush(); 
  Prep_lcd_Write_Data("Smart ", LINE1_ADDR, "Helmet", LINE2_ADDR); 
  delay(500); 
} 
String sendData (String command , const int timeout , boolean debug) 
{ 
  response = ""; 
  SIM808.println(command); 
  long int time = millis(); 
  while ( (time + timeout ) > millis()) 
  { 
    while (SIM808.available()) 
    { 
      char c = SIM808.read(); 
      if ((c >= 0x20)  && (c <= 0x7D) ) 
      { 
        response += c; 
        //ucCount++; 
      } 
    } 
  } 
  if (debug) 
  { 
    Serial.println(response); 
  } 
  return response; 
} 