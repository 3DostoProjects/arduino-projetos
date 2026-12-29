/*
 * Data logger para Excel com Arduino Leonardo
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: o arquivo LICENSE vale só para a minha parte.
 * Há trechos de terceiros, creditados no README desta pasta.
 */

//**********************************************************************************
/*                                                                                 *
     SKETCH:  Data Logger com Envio ao Excel via Teclado (Leonardo ou Micro)       *
     AUTOR:   Dostoiewsky Carvalho                               *
     EMPRESA: 3DostoProject                                                        *
     DATA:    05/08/2021                                                           *
     ATUALIZADO:../../....                                                         *
*/                                                                               //*
//**********************************************************************************
//BIBLIOTECAS
#include <Keyboard.h> //Objeto para emulador de teclado (Leonardo ou Micro)
#include <Wire.h>     //Monitor serial

//PINAGEM DO CIRCUITO
#define pinPause 12   //Conecte o pino 12 ao GND para parar o teclado 
#define led1 7

//PROTOTIPO DAS FUNCOES
void estadoPause();
void erroCritico();
void teclaEnter();
void teclaTAB();

//**********************************************************************************
// Void Setup
void setup() {

//INICIO DOS PINOS
  pinMode(pinPause, INPUT_PULLUP);
  pinMode(led1, OUTPUT);

//INICIO DO MONITOR SERIAL
  Serial.begin(9600);
  
//INICIO DO EMULADOR DE TECLADO
  Keyboard.begin();
 
}//end setup

//**********************************************************************************
// Void Loop
void loop() {

//PARA FACILITAR FUTURAS CARGAS
//Pino 12 no GND para o teclado 
  if (!digitalRead(pinPause))
  {
    estadoPause();
    return;
  }

  digitalWrite(led1, HIGH);
  if(digitalRead(led1) == 1)
  {
    Serial.println("LED LIGADO");
    Keyboard.print('1');
    teclaTAB();
    delay(3000);
  }
  
  digitalWrite(led1, LOW);
  if(digitalRead(led1) == 0)
  {
    Serial.println("LED DESLIGADO");
    Keyboard.print('0');
    teclaTAB();
    teclaEnter();
    delay(3000);
  }
   
}//end loop

//**********************************************************************************
//FUNCAO PARA AGUARDAR ANTES DE INICIAR O SETUP PARA NAO PREJUDICAR FUTURAS CARGAS
void estadoPause() {
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);   
  delay(100);                       
  digitalWrite(LED_BUILTIN, LOW);    
  delay(900);                       
}

//FUNCAO PARA AVISO DE ERRO CRITICO ATRAVES DO LED INTERNO DO ARDUINO
void erroCritico() {
  pinMode(LED_BUILTIN, OUTPUT);
  while (true) {
    digitalWrite(LED_BUILTIN, HIGH);   
    delay(200);                       
    digitalWrite(LED_BUILTIN, LOW);    
    delay(200);                       
  }
}

//FUNCAO PARA ENVIAR O APERTO DE UM ENTER
void teclaEnter() {
  Keyboard.press(KEY_RETURN);   // PRESSIONA O ENTER
  delay(50);                   // ESPERA 50 MILISSEGUNDOS
  Keyboard.release(KEY_RETURN); // SOLTA O ENTER
}

//FUNCAO PARA ENVIAR O APERTO DE UM TAB
void teclaTAB() {
  Keyboard.press(KEY_TAB);   // PRESSIONA O TAB
  delay(50);                // ESPERA 50 MILISSEGUNDOS
  Keyboard.release(KEY_TAB); // SOLTA O TAB
}
