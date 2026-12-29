/*
 * Super Meter: trena ultrassônica
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: o arquivo LICENSE vale só para a minha parte.
 * Há trechos de terceiros, creditados no README desta pasta.
 */

// Função para calcular a distância medida pelo sensor ultrassônico
// Variáveis externas
extern int distance;
extern long duration;
extern int setpoint;
extern const int sirene;
extern const int trigPin;
extern const int echoPin;

int calculateDistance(){ 
  
    if (distance < setpoint){       //se a distância medida for menor que o setpoint
        digitalWrite(sirene, HIGH);
    }
    else{
        digitalWrite(sirene, LOW);
    }
    digitalWrite(trigPin, LOW);     //define o trigPin no estado LOW por 2 micro segundos
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);    //define o trigPin no estado HIGH por 10 micro segundos
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);
    duration = pulseIn(echoPin, HIGH);  // // lê o tempo em que echo permanece em nível alto, tempo dado em microsegundos
    distance= duration*0.034/2;         // D = T [seg] * 340 [m/seg] / 2 // Converte o tempo para segundos: T = T/1000000; 
    return distance;
} //end calculateDistance
//---------------------------------------------------------------------------
