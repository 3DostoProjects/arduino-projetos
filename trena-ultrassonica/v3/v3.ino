/*
 * Super Meter: trena ultrassônica
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: o arquivo LICENSE vale só para a minha parte.
 * Há trechos de terceiros, creditados no README desta pasta.
 */

/* *************************************************************************
 *  Projeto Super Meter v.3
 *  Melhoria no layout do software
 *  Ajuste do Setpoint através de um potenciômetro. Inserido um display LCD.
 *  Retirado o efeito pisca do LCD. Inserido um botão para desligar a retro- 
 *  iluminação. 
 *  Data inicial: 23/02/2021
 *  Atualizado em: 19/11/2021
 *  Autor: Dostoiewsky Carvalho
 **************************************************************************/
//---------------------------------------------------------------------------
// Bibliotecas 
#include "ultrassonic.h"
#include <Wire.h>   //I2C
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27,16,2); 

// Define os pinos de disparo e eco do sensor ultrassônico
const int trigPin = 9;
const int echoPin = 8;
const int sirene = 10;

#define pot A0       //potenciômetro para ajustar o setpoint
#define pinBotao 7   //botão para ligar e desligar a retroalimentação

// Variáveis de duração e distância
long duration;
int  distance;

int  setpoint;  //variável para o ponto de ajuste pelo potenciômetro

int pressionado = 0;  //armazena o valor lido quando o botão for pressionado
int ligado = 0;       //armazena o estado da retroalimentação

// Declaração das Funções
//int calculateDistance();

//---------------------------------------------------------------------------
void setup() {
  
    pinMode(trigPin, OUTPUT);   //define o trigPin como uma saída
    pinMode(echoPin,  INPUT);   //define o echoPin como uma entrada
    pinMode(sirene,  OUTPUT);
    pinMode(pinBotao, INPUT_PULLUP);
    Serial.begin(9600);
    Serial.println("3DProjects <2021>");
    Serial.println("Inicializando...");
    Serial.println(" -- -- -- ");
    Serial.println(" -- -- -- ");
  
// Inicializa o LCD                   
    lcd.init();
    lcd.backlight();   //ativa a retroiluminação
  
// Apresenta a mensagem inicial no LCD
    lcd.setCursor(0,0);
    lcd.print("Super Meter v.3");
    lcd.setCursor(0,1);
    lcd.print("Inicializando...");
    delay(5000);
    lcd.clear(); //limpa a tela
    lcd.setCursor(0,0);
    lcd.print("Dist:");
    lcd.setCursor(0,1);
    lcd.print("SetP: ");


} // end setup
//---------------------------------------------------------------------------
void loop() {

    distance = calculateDistance();       //chama a função para calcular a distância medida pelo sensor
    if(distance > 400) distance = 400;    //para não ler valores acima de 4 metros.
    setpoint = map(analogRead(pot), 0, 1023, 0, 400);   //mapeamento do valor lido pelo pot para distanc máx. sensor (4 metros)
        
    Serial.print("Distancia: "); 
    Serial.print(distance);      //envia o valor da distância para a porta serial
    Serial.println("cm");
    Serial.print("Pot: ");
    Serial.println(analogRead(pot));
    Serial.print("SetPoint: ");
    Serial.print(setpoint);
    Serial.println(" cm");
    Serial.println(" -- -- -- ");
    
  //lcd.clear(); //com a artimanha abaixo não precisa desse comando que causa o efeito pisca
    
    lcd.setCursor(6,0);
    lcd.print(distance);  //atualiza a distância
    lcd.print("cm  ");    //cm com espaços para limpar a tela quando o valor atualizar
    lcd.setCursor(6,1);
    lcd.print(setpoint);  //atualiza o setpoint
    lcd.print("cm  ");    //cm com espaços para limpar a tela quando o valor atualizar

 // Botão para ligar-desligar a retroiluminação
    pressionado = digitalRead(pinBotao);  //lendo o botão
    if (pressionado == LOW) {   //se o botão for pressionado
        delay(200);  //para evitar erro de interpretação
        switch(ligado){    //ALTERNE
            case(0):   //se ligado for 0;
            lcd.noBacklight();   //desliga a retroiluminação
            ligado = 1;   //variável ligado vale 1
            break;  //encerra a execução do case 0

            case(1):  //se ligado for 1
            lcd.backlight();   //ativa a retroiluminação
            ligado = 0;   //variável ligado vale 1
            break;  //encerra a execução do case 1
    }    
  }

       
 } //end loop
//---------------------------------------------------------------------------
