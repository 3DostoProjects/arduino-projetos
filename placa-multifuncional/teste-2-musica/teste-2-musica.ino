/*
 * Testes da placa multifuncional
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: veja o arquivo LICENSE
 */

//********************************************************************
 /*
 * Testes na Placa Multifuncional
 * Dostoiewsky C.C. 17/07/2021
 * 
 */
//********************************************************************
/* Bibliotecas */

#include <Wire.h>   //I2C
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,16,2); 

//********************************************************************
/* Mapeamento de Hardware */

#define LM35 A2
#define LDR A1
#define led_verm 12
#define led_azul 13
#define buzzer 5
#define sw1 2
#define sw2 3
#define pot A0

//********************************************************************
/* Constantes e Variáveis Globais */

int luz = 0;
unsigned long tempoanterior1 = 0;
unsigned long tempoanterior2 = 0;
unsigned long tempoanterior3 = 0;
unsigned long tempoanterior4 = 0;

//********************************************************************
void setup() {

    Serial.begin(9600);
    //analogReference(INTERNAL); //Range do LM35 é de 1.1 volts.
    pinMode(led_verm, OUTPUT);
    digitalWrite(led_verm, LOW);
    pinMode(buzzer, OUTPUT);
    digitalWrite(buzzer, LOW);
    pinMode(led_azul, OUTPUT);
    digitalWrite(led_azul, LOW);
    pinMode(sw1, INPUT);
    pinMode(sw2, INPUT);

    //inicializa o LCD                   
    lcd.init();
    lcd.backlight(); // (Opcional) Ativa a retroiluminação
  
    //Apresenta a mensagem inicial no LCD
    lcd.setCursor(1,0);
    lcd.print("3DostoProjects");
    delay(3000);
    lcd.clear(); //limpa a tela
    lcd.setCursor(0,0);
    lcd.print("Rotat:");
    lcd.setCursor(0,1);
    lcd.print("Volts:");
    //lcd.setCursor(12,1);
    //lcd.print("V");
    

}
//********************************************************************
void loop() {

  /* LM35 - LDR - Rotation e mesnagem no Monitor Serial */  

    int analogTemp35 = analogRead(LM35); //valor analógico
    float volts = (analogTemp35 / 1023.0) * 5; //valor convertido para Volts
    float tempC = volts * 100;   //10mV = 1°C  //valor em graus Celsius
    delay(5);
    luz = analogRead(LDR);
    luz = map(luz, 0, 1023, 0, 100);   //converte vl. analogico para porcentagem
    

    if(millis() - tempoanterior1 >= 5000)
    { tempoanterior1 = millis();
    
      Serial.print("LM35: ");  
      Serial.print(analogRead(LM35));  //valor analogico LM35
      Serial.print("  ");
      Serial.print(volts);  //valor de tensão LM35
      Serial.print("V");
      Serial.print("  ");
      Serial.print((int) tempC);  //valor em graus Celsis;  *Casting p/apresentar a temp. s/casas decimais
      Serial.println(".C");
      Serial.print("LDR:  "); 
      Serial.print(analogRead(LDR));   //valor analogico LDR
      Serial.print("  ");
      Serial.print(luz);      //valor analogico LDR convertido em porcentagem
      Serial.print("% \n");
      Serial.print("Potenciometro: ");
      Serial.print(analogRead(A0));   //leitura analogica do rotation(pot)
      Serial.print("  ");
      Serial.print((float)(analogRead(A0)*5)/1023); //valor do rotation(pot) em Volts; *Casting para float
      Serial.print("V");
      Serial.print("\n\n");
    }
  //********************************************************************
  /* Se a variável luz for menor que 60% acende o led vermelho e mensagem no Monitor Serial */
 
    if (luz <= 60) //se a iluminação for menor que 60%
    { 
      digitalWrite(led_verm, HIGH);
      tone(buzzer, 392);     //frequência da nota sol
      Serial.print(luz); Serial.print("%: ");
      Serial.println("LED LIGADO! \n");
      delay(50);
    
    }else{
      digitalWrite(led_verm, LOW);
      noTone(buzzer);
    }
//********************************************************************
  /* Pisca led azul */

     if(millis() - tempoanterior2 >= 300)
     {
       tempoanterior2 = millis();
       digitalWrite(led_azul, !digitalRead(led_azul));
     }
//********************************************************************      
  /* Pressionando o sw1 o led vermelho pisca a cada 300ms */

  if(millis() - tempoanterior3 >= 300)
  {
    tempoanterior3 = millis();
    if(digitalRead(sw1) == LOW)
      digitalWrite(led_verm, HIGH);
    else
      digitalWrite(led_verm, LOW);
  } 
//********************************************************************
  /* Pressionando o sw2 toca uma música e aparece mensagem no LCD e Monitor Serial  */

    if(digitalRead(sw2) == LOW)
      
    {   
        Serial.print("Escuta a musica!!! \n\n");   //escreve no monitor serial
        lcd.setCursor(11,0);
        lcd.print("Music");    //escreve "Music" no LCD
        tone(buzzer,262,200); //DO
        delay(200);
        tone(buzzer,294,300); //RE
        delay(200);
        tone(buzzer,330,300); //MI
        delay(200);
        tone(buzzer,349,300); //FA
        delay(300);
        tone(buzzer,349,300); //FA
        delay(300);
        tone(buzzer,349,300); //FA
        delay(300);
        tone(buzzer,262,100); //DO
        delay(200);
        tone(buzzer,294,300); //RE
        delay(200);
        tone(buzzer,262,100); //DO
        delay(200);
        tone(buzzer,294,300); //RE
        delay(300);
        tone(buzzer,294,300); //RE
        delay(300);
        tone(buzzer,294,300); //RE
        delay(300);
        tone(buzzer,262,200); //DO
        delay(200);
        tone(buzzer,392,200); //SOL
        delay(200);
        tone(buzzer,349,200); //FA
        delay(200);
        tone(buzzer,330,300); //MI
        delay(300);
        tone(buzzer,330,300); //MI
        delay(300);
        tone(10,330,300); //MI
        delay(300);
        tone(buzzer,262,200); //DO
        delay(200);
        tone(buzzer,294,300); //RE
        delay(200);
        tone(buzzer,330,300); //MI
        delay(200);
        tone(buzzer,349,300); //FA
        delay(300);
        tone(buzzer,349,300); //FA
        delay(300);
        tone(buzzer,349,300); //FA
        delay(300);
        lcd.setCursor(11,0);
        lcd.print("     ");    //artificio p/limpar "Music" no LCD
    }
    else
        noTone(buzzer);        
//********************************************************************
//LCD I2C
    //Mostra os valores do Rotation no LCD
  
    if(millis() - tempoanterior4 >= 700) { 
    tempoanterior4 = millis();
    lcd.setCursor(7,0);
    lcd.print(analogRead(A0));   //valor analógico 
    lcd.setCursor(7,1);
    lcd.print((float)(analogRead(A0)*5)/1023);    //valor convertido para Volts
  }
  
} //end void loop
