/*
 * Super Meter: trena ultrassônica
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: o arquivo LICENSE vale só para a minha parte.
 * Há trechos de terceiros, creditados no README desta pasta.
 */

/* *************************************************************************
 *  Projeto Super Meter v.4
 *  v.4 Inclusão do menu com múltiplas funções atravès do encoder Ky-040.
 *  Do sensor temperatura NTC 10K.
 *  v.3 Melhoria no layout do software. Inclusão da biblioteca ultrassonic. 
 *  v.2 Ajuste do Setpoint através de um potenciômetro. Inserido um display LCD.
 *  Retirado o efeito pisca do LCD. Inserido um botão para desligar a retro- 
 *  iluminação. 
 *  Data inicial: 23/02/2021
 *  Atualizado em: 20/11/2021
 *  Autor: Dostoiewsky Carvalho
 **************************************************************************/
// Bibliotecas para o display
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,16,2);

// Biblioteca para o TimerOne
#include <TimerOne.h>         //cronometro e enconder
#include "timer.h";

// Biblioteca para o sensor ultrassônico
#include "ultrassonic.h";

// Biblioteca para o NTC 10K
#include <Thermistor.h>        
Thermistor temp(1);              //indica que o NTC está conectado ao A1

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

// Pinos e variáveis do encoder
const int SW = 13;                 //define o botão no pino 13
const int CLK = 11;                //define o CLK no pino 11
const int DT = 12;                 //define o DT no pino 12

byte L_botao = 1;             //variável para fazer a leitura do botão   
byte LA_botao = 1;            //variável para verificar a leitura anterior do botão
unsigned long tempo = 0;      //variável para contagem do tempo
int referencia = 0;           //variável para referencia de posicao do encoder
int direcao = 0;              //variável para detecção da direção do encoder
int rotacao = 0;              //variável para detecção da rotação do encoder
byte tela = 1;                //variável para controlar a mudança de tela no menu
bool limpar_lcd = 0;          //variável para limpar todos os caracteres do lcd
 
//Caractere especial para graus celcius (temperatura)
byte grau[8] = {    
  0b00110,
  0b01001,
  0b01001,
  0b00110,
  0b00000,
  0b00000,
  0b00000,
  0b00000
};

// Declaração das Funções
void timer();

//--------------------------------------------
// Setup
void setup(){
  Timer1.initialize(1000);             //obs.: 1000000 é igual a 1 segundo. E, 1000  é igual a 1 milissegundo
  Timer1.attachInterrupt(Timer);       //TimerOne é anexado ao "void Timer ()"
 
  pinMode (CLK,INPUT);                 //define o CLK como entrada
  pinMode (DT,INPUT);                  //define o DT como entrada
  pinMode (SW,INPUT_PULLUP);           //define o SW (botão) como entrada pullup
  referencia = digitalRead(CLK);       //faz a leitura do CLK e armazena na variavel referencia

  pinMode(trigPin, OUTPUT);   //define o trigPin como uma saída
  pinMode(echoPin,  INPUT);   //define o echoPin como uma entrada
  pinMode(sirene,  OUTPUT);
  pinMode(pinBotao, INPUT_PULLUP);
    
// Inicializa o LCD                   
  lcd.init();
  lcd.backlight();   //ativa a retroiluminação

  lcd.createChar(1, grau);   //cria um novo caractere com o nome de grau
                             //tem que fica após a inicialização do lcd
  
  
// Apresenta a mensagem inicial no LCD
  lcd.setCursor(0,0);
  lcd.print(F("Super Meter v.4"));
  lcd.setCursor(0,1);
  lcd.print(F("Inicializando..."));
  delay(5000);
  lcd.clear(); //limpa a tela
  
} //end setup
//-------------------------------------------- 
void loop(){
 
// === Ações no display LCD === // 
       if (tela==1){                          //se a variável tela for igual a zero, faça...
       lcd.setCursor(0,0);                    //posiciona o cursor no display (caracter, linha)      
       lcd.print(F(" MENU PRINCIPAL "));      //imprime o texto entre aspas (espaço vazio)
       lcd.setCursor(0,1);                    //posiciona o cursor no display (caracter, linha)      
       lcd.print(F(">Cronometro     "));      //imprime o texto entre aspas (espaço vazio)
       }
       else if (tela==2){                            
       lcd.setCursor(0,0);                        
       lcd.print(F(" MENU PRINCIPAL "));      
       lcd.setCursor(0,1);                     
       lcd.print(F(">Ultrassonic    "));     
       }
       else if (tela==3){                            
       lcd.setCursor(0,0);                        
       lcd.print(F(" MENU PRINCIPAL "));      
       lcd.setCursor(0,1);                     
       lcd.print(F(">Reset          "));     
       }
       else if (tela==10){ 
       int temperatura = temp.getTemp();   //a variável temperatura recebe o valor lido no NTC 

       // Para transformar os segundos em HH:MM:SS
       int segundos = tempo/1000;         //void Timer 1mS então divide por 1000 para segundos
       int h, m, s, resto;                //variáveis para horas, minutos e segundos
       h = segundos /3600;
       resto = segundos %3600;
       m = resto /60;
       s = resto %60;
                          
       lcd.setCursor(0,0);                        
       lcd.print(F(" Cronometro     "));
      
       lcd.setCursor(3,1);                     
       lcd.print(h);                  //horas
       lcd.print(F(":"));
       lcd.print(m);                  //minutos
       lcd.print(F(":"));
       lcd.print(s);                  //segundos
       
       lcd.setCursor(12,1); 
       lcd.print(temperatura);      //imprime o valor atual da temperatura
       lcd.write(1);                //imprime o caractere especial grau celcius
       lcd.print(F("C"));           //imprime o texto entre aspas

       // Um bip a cada 15 minutos se segundos for igual a zero
       if(s == 0 && (m == 0 || m == 15 ||m == 30 ||m == 45)) {
        
          tone(sirene, 523);        //DÓ
          delayMicroseconds(50);    //se colocar um delay maior causa atraso proporcional no cronômetro
          noTone(sirene);
          }
       }
       else if (tela==20){                            
       distance = calculateDistance();       //chama a função para calcular a distância medida pelo sensor
       if(distance > 400) distance = 400;    //para não ler valores acima de 4 metros.
       setpoint = map(analogRead(pot), 0, 1023, 0, 400);   //mapeamento do valor lido pelo pot para distanc máx. sensor (4 metros)
       
       lcd.setCursor(0,0);
       lcd.print(F("Dist:"));
       lcd.setCursor(0,1);
       lcd.print(F("SetP: "));
       lcd.setCursor(6,0);
       lcd.print(distance);   //atualiza a distância
       lcd.print("cm  ");     //cm com espaços para limpar a tela quando o valor atualizar
       lcd.setCursor(6,1);
       lcd.print(setpoint);   //atualiza o setpoint
       lcd.print(F("cm  "));  //cm com espaços para limpar a tela quando o valor atualizar       
       }   
       else if (tela==30){                            
       lcd.setCursor(0,0);                        
       lcd.print(F("   RESET        "));      
       lcd.setCursor(0,1);                     
       lcd.print(F(" ACIONADO!      "));
       tempo=0;               //reseta o tempo para zero
       }
       
       if (limpar_lcd==1){    //limpa a tela sempre que apertar um botão
         lcd.clear();         //limpa a tela
         limpar_lcd=0;        //variável fica com valor igual a zero   
       }
//--------------------------------------------
// Botão para ligar-desligar a retroiluminação
    pressionado = digitalRead(pinBotao);  //lendo o botão
    if (pressionado == LOW) {   //se o botão for pressionado
        delay(250);  //para evitar erro de interpretação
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
//--------------------------------------------
