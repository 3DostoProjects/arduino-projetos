/*
 * Estudos básicos
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: veja o arquivo LICENSE
 */

/********************************************************************
 * COMO AGUARDAR NO SETUP POR DADO ENVIADO PELA SERIAL
 * PODE USAR O EXEMPLO PARA ADQUIRIR DADO POR UM SENSOR, BLUETOOTH,
 * ETC.
 *******************************************************************/
//Definindo os pinos (Constantes)
const int led = 13;

//Variáveis Globais
String tempoRecebido;

/*******************************************************************/
void setup() {

  pinMode(led, OUTPUT);
  digitalWrite(led, LOW);
    
  Serial.begin(9600);  
  Serial.print("Digite o intervalo de tempo: ");

  while(Serial.available() == 0){        //enquanto valor recebido na serial for 0 continua preso no laço
  
  }
  tempoRecebido = Serial.readString();    //armazena o valor recebido
} //end setup
/*******************************************************************/
void loop() {
  
    digitalWrite(led, HIGH);
    delay(tempoRecebido.toInt());      //a variavel tempo eh convertida de string para inteiro
  
    digitalWrite(led, LOW);    
    delay(tempoRecebido.toInt());     //a variavel tempo eh convertida de string para inteiro
  
  
} //end loop
/*******************************************************************/
