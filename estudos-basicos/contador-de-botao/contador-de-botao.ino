/*
 * Estudos básicos
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: veja o arquivo LICENSE
 */

/*
 * Programa 01 - CONTANDO QUANTAS VEZES O BOTAO FOI APERTADO
 * Usando IF e WHILE
 * GVensino #39
 * Enquanto o botao estiver pressionado ele fica dentro do while e não faz nada
 * Efeito Boucing (repique faz parecer q foi apertado varias vezes)
 * 
 * Programa 02 - USANDO A SERIAL PARA ENVIAR E RECEBER DADOS
 * Usando Serial.available  e Serial.read (um caractere de cada vez)
 * Envia um caractere de cada vez
 * GVensino #40 #41
 * 
 * Programa 03 - USANDO A SERIAL PARA LIGAR E DESLIGAR UM LED
 * Usando Serial.available  e Serial.read (um caractere de cada vez)
 * Ver nota sobre o uso de aspas simples
 * GVensino #42
 * 
 * Programa 04 - LENDO STRINGS (PALAVRAS) PELA SERIAL
 * Usando Serial.readString
 * Serial.setTimeout(50) ajusta o tempo (time out) no setup() quando necessario. O padrao eh 1000. Se tirar essa linha ele volta para o padrao.
 * .equalsIgnoreCase("") deixa de ser case sensitive
 * GVensino #43
 */

#define botao 2
#define led 13
int x;  //(Programa01)_Variavel q vai acumular numero vezes o botao for apertado


void setup() {

  pinMode(botao, INPUT_PULLUP);
  pinMode(led, OUTPUT);
  Serial.begin(9600);
  Serial.setTimeout(50);  // (Programa 04)_Strings: ajusta o Time Out no setup() quando necessario . O padrao eh 1000. Se tirar essa linha ele volta para o padrao.

}

void loop() {
/*
//=====================================================
//================  PROGRAMA 01  ======================
  
  if(!digitalRead(botao)) {
    x++;
    Serial.println(x);
        if(x==5){
          digitalWrite(led, HIGH);
          delay(1500);
          digitalWrite(led, LOW);
          x=0;
         }
    while(digitalRead(botao)==0){   //Enquanto o botao estiver pressionado ele fica dentro do while e não faz nada
      
    }
  delay(50);   //delay ainda eh necessario devido ao efeito boucing (repique faz parecer q foi apertado varias vezes)
    
    
  }
//================  FIM PROG 01  ======================
*/
//================  PROGRAMA 02  ======================
/*
  char c;                       //variavel c tipo char
  if(Serial.available()>0) {    //Se chegar alguma informação pela serial
    c = Serial.read();          //c passar a ser o que foi lido
    Serial.print(c);            //escreve no monitor o que foi enviado
    
    delay(200);                //com delay percebemos q escreve na tela um caractere de cada vez
  
}
//================  FIM PROG 02  ======================
*/
/*
//================  PROGRAMA 03  ======================
char c;
if( Serial.available()>0 ) {
  c = Serial.read();
    if ( c == 'L' ){                           
    digitalWrite (led, HIGH);
    Serial.println("O led foi LIGADO");     //Quando for Serial.read que so le um caractere por vez usar 'aspas simples'
    }
    if ( c == 'D' ) {
    digitalWrite(led, LOW);
    Serial.println("O led foi DESLIGADO");  //Quando for Serial.read que so le um caractere por vez usar 'aspas simples'
    }
}
//================  FIM PROG 03  ======================
*/
/*
//================  PROGRAMA 04  ======================

  String recebi;
  if( Serial.available() > 0 ) {
      recebi = Serial.readString();        
    
//if( recebi == "LIGA\r\n" ) {          // Case sensitive  // \r return carrier; \n new line; strings usar "aspas duplas" 
      if( recebi.equalsIgnoreCase("LIGA\r\n") )   {           //  .equalsIgnoreCase("") deixa de ser case sensitive
      digitalWrite(led, HIGH);                                
    }
//if( recebi == "DESLIGA\r\n" ) {       // Case sensitive  // \r return carrier; \n new line; strings usar "aspas duplas"
      if( recebi.equalsIgnoreCase("DESLIGA\r\n") ) {          //  .equalsIgnoreCase("") deixa de ser case sensitive
      digitalWrite(led, LOW);                                 
    }
      
}
//================  FIM PROG 04  ======================
*/


}
