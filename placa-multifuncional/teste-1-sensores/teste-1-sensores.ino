/*
 * Testes da placa multifuncional
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: veja o arquivo LICENSE
 */

/*
 * Placa Multifuncional para o Arduíno
 * Dostoiewsky C.C., 07/04/2021
 * Conectados:
 * LCD, SERIAL, LM35, DHT11, BUTTON, LDR
 * LM35 apresentou leitura errada quando junto com os outro dispsitivos. Algum conflito que não identifiquei. 
 * Quando num sketch sozinho funcionou perfeitamente.
 * 
 * 3 FORMAS DE LIGAR O LED POR UM PUSH BUTTON
 * Foram usados conceitos de MILLIS, PISCA LED, IF e ELSE, LIGAR E DESLIGAR LED POR BOTAO, USAR SERIAL, USAR LCD;
 * 
 */

//-------------------------------------------------------------------
//Bibliotecas

#include <Wire.h>   //I2C
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,16,2); 


#include <dht.h>   //sensor de umidade e temperatura


// --- Declaração de Objetos --- DHT11
dht   my_dht;   //objeto para o sensor

// --- Variáveis Globais --- DHT11
int    temperatura = 0x00,   //armazena a temperatura em inteiro
       umidade     = 0x00;   //armazena a umidade em inteiro

#define    dht_pin    4   //pino de sinal do dht11 ligado no digital 4
#define led_azul 13
#define led_vermelho 12
#define LM35 A2
unsigned long tempoAnterior1 = 0; //millis 
boolean estado1 = LOW;  //armazena estado ligado/desligado led_azul durante tempo determinado millis
unsigned long tempoAnterior2 = 0;  //millis
#define LDR A1
#define buzzer 5
#define sw1 2
#define sw2 3
unsigned long tempoAnterior3 = 0;  //millis
int estado2=0;


//-------------------------------------------------------------------
void setup() {

  // inicializa o LCD                   
  lcd.init();
  lcd.backlight(); // (Opcional) Ativa a retroiluminação
  
  // Apresenta a mensagem inicial no LCD
  lcd.setCursor(1,0);
  lcd.print("3DostoProjects");
  delay(3000);
  lcd.clear(); //limpa a tela
  lcd.setCursor(0,0);
  lcd.print("Temp:");
  lcd.setCursor(8,0);
  lcd.print(".C");
  lcd.setCursor(0,1);
  lcd.print("Umid:");
  lcd.setCursor(8,1);
  lcd.print(" %");

  //-------------------------------------------------------------------
  Serial.begin(9600);
  
  pinMode(led_azul, OUTPUT);
  pinMode(led_vermelho, OUTPUT);
  digitalWrite(led_azul, LOW);
  digitalWrite(led_vermelho, LOW);
  pinMode(buzzer, OUTPUT);
  pinMode (sw1, INPUT);
  pinMode (sw2, INPUT);

}

//-------------------------------------------------------------------
void loop() {

   my_dht.read11(dht_pin);

   temperatura = my_dht.temperature;
   umidade     = my_dht.humidity;
  
  float valor_tempLM35 = analogRead(LM35); //valor analógico
  float volts = (valor_tempLM35 / 1023.0) * 5; //valor convertido para volts
  int tempC = volts * 100;   //10mV = 1°C  //valor em graus Celsius
//-------------------------------------------------------------------
//Usando o millis para imprimir na serial a cada 5 segundos
 
  if(millis() - tempoAnterior2 >= 5000) { 
  tempoAnterior2 = millis();
  Serial.print("Temperatura LM35: ");
  Serial.print(tempC); 
  Serial.println(".C");
  Serial.print("LDR: ");
  Serial.println(analogRead(A1));
  Serial.print("Temperatura DHT11: ");
  Serial.print(temperatura);
  Serial.println(".C");
  Serial.print("Umidade DHT11: ");
  Serial.print(umidade);
  Serial.println("%");
  Serial.println(""); //quebra de linha
  Serial.println(""); //quebra de linha

  }
//-------------------------------------------------------------------  
//Usando o millis para piscar o led a cada 1 segundos
 
  if(millis() - tempoAnterior1 >= 1000) { 
    tempoAnterior1 = millis();

  digitalWrite(led_azul, estado1);
    estado1 = !estado1;
  }
//-------------------------------------------------------------------  
 //Quando o valor LDR<700 liga o led e dispara a buzina por 100ms
  
  if(analogRead(A1) < 700) {
    digitalWrite(led_vermelho, HIGH);
    tone(buzzer,392); //frequência nota Sol em Hz
    delay(100);
    noTone(buzzer);  
    Serial.println ("ACABOU A LUZ: - LED LIGADO !!!");
    }
    //else digitalWrite(led_vermelho, LOW);  //linha conflita com a função do botao sw1
//-------------------------------------------------------------------
//Entrada digital - Botão sw1
/*  //Wagner Rambo
  static char estado2;

  if(digitalRead(sw1)) estado2=1;  //Quando botão for pressionado a estado2 atualiza para 1 (verdadeira)
  
  if(!digitalRead(sw1) && estado2)  //Quando botão for solto e estado2 for 1 (verdadeira) executa o que está entre as chaves
  {
    estado2=0;
    digitalWrite(led_vermelho, !digitalRead(led_vermelho));
    delay(30);  
  }
  */
/*
Dostoiewsky C.C.
  if(digitalRead(sw1) == LOW) {digitalWrite((led_vermelho),!digitalRead(led_vermelho));
  delay(300);
  }
*/

//Marlon Nardi
  if(digitalRead(sw1) == HIGH){// Se o botão for pressionado
  estado2 = 1;// Variável estado2 armazena número 1
  }

  if(digitalRead(sw1) == LOW && estado2 == 1){// Se o botão for solto e a variável estado2 for igual a 1
  digitalWrite(led_vermelho, !digitalRead(led_vermelho));//Liga e desliga o LED somente em uma linha toda vez que a linha for executada 
  estado2 = 0;/// Variável valor armazena número 0
  }

//-------------------------------------------------------------------           
//LCD I2C
  //Mostra o valor da temperatura do DHT11
  
  if(millis() - tempoAnterior3 >= 7500) { 
  tempoAnterior3 = millis();
  lcd.setCursor(6,0);
  lcd.print(temperatura);    

  //Mostra o valor da umidade do DHT11
  lcd.setCursor(6,1);
  lcd.setCursor(6,1);
  lcd.print(umidade);    
  }
 
//-------------------------------------------------------------------
}
