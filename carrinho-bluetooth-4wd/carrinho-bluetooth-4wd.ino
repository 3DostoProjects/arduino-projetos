/*
 * Carrinho 4WD por Bluetooth
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: veja o arquivo LICENSE
 */

/*
 * SKETCH PARA CONTROLAR 2 (ou 4) MOTORES VIA APLICATIVO BLUETOOTH RC CONTROLER (HC-05 ou HC-06)
 * RX na porta 0 e TX na porta 1. Retirar os cabos RX e TX quando for transmitir o Sketch. 
 * Negativo da Ponte H no negativo do arduino.
 * SÃO DUAS SAÍDAS DA PONTE H,<(DOIS MOTORES LIGADOS EM PARALELO)>, MOTOR A e MOTOR B. ENTÃO DUAS SAÍDAS ESTÃO EM HIGH E DUAS EM LOW PARA IR PARA FRENTE OU PARA TRÁS.
 * ENQUANDO PARA DIREITA OU ESQUERDA TEREMOS UMA SAÍDA EM HIGH E TRÊS EM LOW.
 * 
 * DostoiewskyCC, 06/01/2021.
 */

#include <SoftwareSerial.h>

SoftwareSerial mySerial(0, 1); // RX | TX
int command ;
void setup() {
   Serial.begin(9600);
   mySerial.begin(9600);
   Serial.println("You're connected via Bluetooth");
   pinMode(6,OUTPUT);   //left motors forward
   pinMode(7,OUTPUT);   //left motors reverse
   pinMode(8,OUTPUT);   //right motors forward
   pinMode(9,OUTPUT);   //right motors reverse

}

void loop() {
   if (mySerial.available())
   {
    command=(mySerial.read());
    if (command == 'F')
    {
      Serial.println("Forward");
      digitalWrite(9,HIGH);
      digitalWrite(8,LOW);
      digitalWrite(7,HIGH);
      digitalWrite(6,LOW);           
    
    }
    
        else if (command == 'B')
    {
      Serial.println("Reverse");
      digitalWrite(9,LOW);
      digitalWrite(8,HIGH);
      digitalWrite(7,LOW);
      digitalWrite(6,HIGH);
    }
    
        else if (command == 'L')
    {
      Serial.println("Left");
      digitalWrite(9,LOW);
      digitalWrite(8,LOW);
      digitalWrite(7,HIGH);
      digitalWrite(6,LOW);
    }

        else if (command == 'R')
    {
      Serial.println("Right");
      digitalWrite(9,HIGH);
      digitalWrite(8,LOW);
      digitalWrite(7,LOW);
      digitalWrite(6,LOW);
    }

        else if (command == 'S')
    {
      Serial.println("Stop");
      digitalWrite(9,LOW);
      digitalWrite(8,LOW);
      digitalWrite(7,LOW);
      digitalWrite(6,LOW);
    }
   delay(30);
  }
}
