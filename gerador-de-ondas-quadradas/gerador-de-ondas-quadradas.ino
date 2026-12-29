/*
 * Gerador de ondas quadradas
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: veja o arquivo LICENSE
 */

/*
 * GERADOR DE ONDAS QUADRADAS
 * O Timerl.initialize (1000) = 1kHz; (500) = 2kHz; 
 * O PMW vai de 0 a 255 mas com a biblioteca TimerOne consegue ir de 0 a 1023.
 */

#include <TimerOne.h> 
void setup() { 
    pinMode(9, OUTPUT);      // Declaração de pino 9 como saída
    pinMode(10, OUTPUT);     // Declaração de pino 10 como saída
    Timer1.initialize(1000); // Inicialização de Timer com 1 kHz
    Timer1.pwm(9, 512);      // Geração de sinal PWM em 512 (1/2 ciclo)
    Timer1.pwm(10, 255);     // Geração de sinal PWM em 255 (1/4 ciclo)
} 
void loop() { 
    // Loop vazio 
} // Fim do programa
