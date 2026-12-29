/*
 * Rádio FM com TEA5767 e OLED
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: o arquivo LICENSE vale só para a minha parte.
 * Há trechos de terceiros, creditados no README desta pasta.
 */

/*
      Receptor de Rádio com TEA5767
      Potenciômetro (A0) > 50k 
      DostoiewskyCC
      Agosto/2021   
*/
// =============================================================================================================
// --- Bibliotecas ---
#include <Adafruit_SSD1306.h>
#include <Wire.h>               //Biblioteca Wire para protocolo I2C
#include <TEA5767Radio.h>       //Biblioteca para o módulo TEA5767
#define OLED_RESET 4
// =============================================================================================================
// --- Declaração de Objetos ---
TEA5767Radio radio = TEA5767Radio();  //módulo FM
Adafruit_SSD1306 display(OLED_RESET); 
 // =============================================================================================================
// --- Protótipo das Funções ---
void radioFM();                             //função para cálculo das frequencias
// =============================================================================================================
// --- Variáveis Globais --- 
double         frequencia = 87.5,              //armazena frequencia
               frequencia_ant = 87.5;          //armazena frequencia da antena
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
// =============================================================================================================
// --- Configurações Iniciais ---
void setup()
{
//OLed e RTC
    display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
    display.display();
    delay(1500);
    display.clearDisplay();
    Wire.begin();

//Exibe no display por 3s: Hello World! Dostoiewk
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0,0);
  display.println("Hello, world!");
  display.setTextColor(BLACK, WHITE); // 'inverted' text
  display.println(3.141592);
  display.setTextSize(2);
  display.setTextColor(WHITE);
  display.println("Dostoiewsk");
  display.display();
  delay(3000);
  display.clearDisplay();

} //end setup

// =============================================================================================================
// --- Loop Infinito ---
void loop()
{
   
   radioFM(); //chama função do rádio
    
  
} //end loop

// =============================================================================================================
// --- Desenvolvimento das Funções ---

// =============================================================================================================
void radioFM()                              //função para cálculo das frequencias
{

  //Lê entrada analógica zero e armazena em dial
  int dial = analogRead(A0);

  //Calculo da frequencia
  frequencia = ((double)dial * (108.0 - 87.5)) / 1024.0 + 87.5;
  frequencia = ((int)(frequencia * 10)) / 10.0;

  //Se frequencia mudar, atualiza display 
  if (frequencia_ant != frequencia)
  {
    
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(0,0);
    display.println("FM Stereo  3DProjects");
    display.setTextSize(2);
    display.setCursor(0,18);
    display.print("Freq: ");
    display.print(frequencia,1);  //O valor foi colocado para limitar os decimais
    display.print("       MHz");
    display.print(" ");
    display.display();
    display.clearDisplay();
        
    radio.setFrequency(frequencia);
    frequencia_ant = frequencia;


  
  } //end if

 
} //end radioFM
