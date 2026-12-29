/*
 * OPEN-SMART Uno: LEDs, botões e PWM
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: veja o arquivo LICENSE
 */

/*
Testes com a placa OPEN-SMART UNO R3
Usando IF ELSE, Laço FOR, Operador Condicional(?)
Dostoiewsky C.C. --- maio/2021.
//=========================================================================
//======================= PROGRAMAS =======================================
1)- IF ELSE       - cada botao aciona um led
2)- Fading crescente e decrescente em um LED externo numa porta PWM com apenas um laço FOR
3)- Operador Condicional ?  - cada botao aciona um led
4)- Usando vetor led[]={led1, led2, led3} e laço FOR para fazer um sequencial de leds 
5)- Operador Condicional ?  - cada botao aciona um led; e a instrução IF e ELSE para acionar o buzzer
6)- Fading crescente e decrescente em um LED externo numa porta PWM usando dois laços FOR
//=========================================================================
*/

#define bt1 4
#define bt2 3
#define bt3 2
//int button[]={bt1, bt2, bt3};


#define led1 13
#define led2 8
#define led3 7
#define ledPWM 5
int led[] = { led1, led2, led3 };  //ou int led[]={13, 8, 7};

#define buzzer 6



void setup() {
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  pinMode(bt1, INPUT_PULLUP);
  pinMode(bt2, INPUT_PULLUP);
  pinMode(bt3, INPUT_PULLUP);
  pinMode(buzzer, OUTPUT);
  // pinMode (ledPWM, OUTPUT);     // não precisa declarar com saída
}

void loop() {
  /*

//=========================================================================
// 1)- IF ELSE       - cada botao aciona um led
 
  if ( digitalRead(bt1) == 0 )
  {
      digitalWrite(led1, HIGH);
      digitalWrite(buzzer, HIGH);
      delay(50);
      digitalWrite(led1, LOW);
      digitalWrite(buzzer, LOW);
  } 
  else
        if ( digitalRead(bt2) == 0 )
        {
        digitalWrite(led2, HIGH);
        digitalWrite(buzzer, HIGH);
        delay(50);
        digitalWrite(led2, LOW);
        digitalWrite(buzzer, LOW);
        } 
        else
            if ( digitalRead(bt3) == 0 )
            {
            digitalWrite(led3, HIGH);
            digitalWrite(buzzer, HIGH);
            delay(50);
            digitalWrite(led3, LOW);
            digitalWrite(buzzer, LOW);
            }
//=========================================================================
// 2)- Fading crescente e decrescente em um LED nums porta PWM com apenas um laço FOR

  int x = 1;
  for (int i = 0; i > -1; i = i + x) 
    {
    
    analogWrite(ledPWM, i);
    if (i == 255) {
        x = -1; // muda a direção no pico
    }
    delay(10);
  }
  
//=========================================================================  
// 3)- Operador Condicional ?        - cada botao aciona um led

    digitalRead(bt1) == 0 ? digitalWrite(led1, HIGH) : digitalWrite(led1, LOW);
    digitalRead(bt2) == 0 ? digitalWrite(led2, HIGH) : digitalWrite(led2, LOW);
    digitalRead(bt3) == 0 ? digitalWrite(led3, HIGH) : digitalWrite(led3, LOW); 
  
//=========================================================================
 // 4)- Usando vetor led[]={led1, led2, led3} e laço FOR para fazer um sequencial de leds  
 
    for (int i=0 ; i<=2 ; i++)
       {
        digitalWrite( led[i], HIGH);
        delay(150);
        digitalWrite( led[i], LOW);
        delay(150);
       }

//=========================================================================
 // 5)- Operador Condicional ?  - cada botao aciona um led; e a instrução IF e ELSE para acionar o buzzer
 
    digitalRead(bt1) == 0 ? digitalWrite(led1, HIGH) : digitalWrite(led1, LOW);
    digitalRead(bt2) == 0 ? digitalWrite(led2, HIGH) : digitalWrite(led2, LOW);
    digitalRead(bt3) == 0 ? digitalWrite(led3, HIGH) : digitalWrite(led3, LOW); 
     
    if(digitalRead(bt1)==0) 
    {
      digitalWrite(buzzer, HIGH);
    }
    else
         if(digitalRead(bt2)==0) 
         {
           digitalWrite(buzzer, HIGH);
         }
         else
             if(digitalRead(bt3)==0) 
             {
               digitalWrite(buzzer, HIGH);
             }
             else
               {digitalWrite(buzzer, LOW);}
 
//=========================================================================
// 6)- Fading crescente e decrescente em um LED externo numa porta PWM usando dois laços FOR 

  for ( int i=1 ; i<=255 ; i++ )
  {
      analogWrite(ledPWM, i);
      delay(10);
  }
  for ( int i=255 ; i>=1 ; i-- )
  {
      analogWrite(ledPWM, i);
      delay(10);
  }
//=========================================================================
 */
  // 4)- Usando vetor led[]={led1, led2, led3} e laço FOR para fazer um sequencial de leds

  for (int i = 0; i <= 2; i++) {
    digitalWrite(led[i], HIGH);
    delay(300);
    digitalWrite(led[i], LOW);
    delay(300);
  }
  digitalWrite(buzzer, HIGH);
  delay(30);
  digitalWrite(buzzer, LOW);
}
