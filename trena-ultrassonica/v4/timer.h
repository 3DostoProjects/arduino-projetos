/*
 * Super Meter: trena ultrassônica
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: o arquivo LICENSE vale só para a minha parte.
 * Há trechos de terceiros, creditados no README desta pasta.
 */

/* FUNÇÃO TIMER PARA O ENCODER E O CRONÔMETRO
 *  Configurar no SETUP: Timer1.initialize(1000);             //obs.: 1000000 é igual a 1 segundo. E, 1000  é igual a 1 milissegundo
                         Timer1.attachInterrupt(Timer);       //TimerOne é anexado ao "void Timer ()"
                         referencia = digitalRead(CLK);       //faz a leitura do CLK e armazena na variavel referencia
 *  
*/
// Variáveis externas
extern int rotacao, referencia, direcao;
extern const int DT, SW, CLK;
extern byte LA_botao, L_botao, tela;
extern bool limpar_lcd;
extern unsigned long tempo;

// Função Timer  
void Timer (){      
// Controle do KY 040
rotacao = digitalRead(CLK);               //faz a leitura do CLK e armazena na variavel rotacao
     if (rotacao != referencia){          //SE a rotacao for diferente da referencia, faça... (referência no setup ao ligar o arduino)
     if (digitalRead(DT) != rotacao) {    //SE a leitura digital do DT for diferente da rotacao, faça...  (sentido da rotação)        
       direcao--;                         //subtrai 1 no valor da direcao
      } else {                                   
       direcao++;                         //soma 1 no valor da direcao
     }
     if (direcao == 1){
            if (tela==2)tela=1;
       else if (tela==3)tela=2;
       else if (tela==1)tela=3;
       direcao = 0;                       //referência
       }
       if (direcao == -1){
            if (tela==1)tela=2;
       else if (tela==2)tela=3;
       else if (tela==3)tela=1;
       direcao = 0;   
       }
    } 
   referencia = rotacao;

  // Acionamento do Botão SW
  L_botao = digitalRead(SW);
  if (L_botao == 0 && LA_botao == 1) {   //botão foi pressionado(pull_down) antes estava solto
      limpar_lcd=1; 
           if (tela==1)tela=10;
      else if (tela==2)tela=20;
      else if (tela==3)tela=30;
      else if (tela==10)tela=1;
      else if (tela==20)tela=2;
      else if (tela==30)tela=3;   
      delay(30);                         //bounce
      }                         
      LA_botao = L_botao;                //Leitura anterior = Leitura atual
      
 //variável do cronometro: incrementa 1mS.      
  tempo++;
                        
} //end Timer
