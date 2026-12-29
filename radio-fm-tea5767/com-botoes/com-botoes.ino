/*
 * Rádio FM com TEA5767 e OLED
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: o arquivo LICENSE vale só para a minha parte.
 * Há trechos de terceiros, creditados no README desta pasta.
 */

/*------------------------------------------------
    TEA5767 FM Radio Receiver
    Display OLED
    DostoiewskyCC
    Agosto/2021
    D2  - on/off
    D9  - select station
    D13 - mute
/-----------------------------------------------*/
#include<SPI.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>
#include <TEA5767N.h>
#define OLED_RESET 4
//-------------------------------------------
TEA5767N radio = TEA5767N();
Adafruit_SSD1306 display(OLED_RESET); 
//-------------------------------------------
float station[] = {87.9, 88.9, 91.3, 93.5,96.7, 100.1, 102.3, 105.3, 107.7};
int i=0, numStations = *(&station+1)-station;
boolean powerOnOff = false, muteAudio = false;
// =============================================================================================================
// --- Oled Padrão ---

#define NUMFLAKES 10
#define XPOS 0
#define YPOS 1
#define DELTAY 2

#include <Adafruit_GFX.h>
#define LOGO16_GLCD_HEIGHT 16
#define LOGO16_GLCD_WIDTH 16

#if (SSD1306_LCDHEIGHT != 32)
//#error("Height incorrect, please fix Adafruit_SSD1306.h!");
#endif
//===============================================================
void setup()
{ 
    pinMode(9,INPUT); pinMode(13,INPUT);
    radio.setStereoNoiseCancellingOn();
  
    attachInterrupt(0, ISR_powerOnOff, RISING);

// OLed e RTC
    display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
    display.display();
    delay(1500);
    display.clearDisplay();
    Wire.begin();

// Exibe no display por 3s: Hello World!
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(0,0);
    display.println("Hello, world!");
    display.setTextColor(BLACK, WHITE); // 'inverted' text
    display.println(3.141592);
    display.setTextSize(2);
    display.setTextColor(WHITE);
    display.println("FM TEA5767");
    display.display();
    delay(3000);
    display.clearDisplay();

  
} // end setup

//===============================================================
void loop()
{ 
  if(powerOnOff == false)
  {
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(0,0);
    display.println("FM Stereo 3DProjects");
    display.setTextSize(2);
    display.setCursor(0,18);
    display.print("Power OFF ");
    display.display();
    radio.setStandByOn();
  }
  if(powerOnOff == true)
  {
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(0,0);
    display.println("Power ON");
    display.setTextSize(2);
    display.setCursor(0,18);
    display.print("Select    Station ");
    display.display();
    radio.setStandByOff();
    radio.mute();
  }
  //-------------------------------------------
  while(powerOnOff)
  {
    if(digitalRead(9) == HIGH) changeStation();
    if(digitalRead(13) == HIGH) muteStatus();
  }
}
//===============================================================
void changeStation()
{
    radio.turnTheSoundBackOn();
    radio.selectFrequency(station[i]);
    display.clearDisplay();
    delay(200);
  //if(radio.isStereo()==1) display.print("FM Stereo"); 
  //if(radio.isStereo()==0) display.print("FM Mono");

    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(0,0);
    display.println("FM Stereo 3DProjects");
  
    display.setTextSize(2);
    display.setCursor(0,18);
    display.print("Freq:");
    display.print(radio.readFrequencyInMHz(),1);  //O valor foi colocado para limitar os decimais
    display.print("       MHz");
    display.print(" ");
    display.display();
    display.clearDisplay();
  
   
    i++;
    if(i == numStations) i = 0;
}
//===============================================================
void ISR_powerOnOff()
{
    powerOnOff = !powerOnOff;
    display.clearDisplay();
}
//===============================================================
void muteStatus()
{
    delay(200);
    muteAudio = !muteAudio;
    if(muteAudio == true) radio.mute();
    else radio.turnTheSoundBackOn();
}
