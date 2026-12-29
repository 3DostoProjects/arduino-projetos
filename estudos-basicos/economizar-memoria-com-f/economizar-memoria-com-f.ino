/*
 * Estudos básicos
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: veja o arquivo LICENSE
 */

/**************************************************************************************************************************
 *  Usando a funcao F, nativa da IDE do Arduino, conseguimos reduzir muito o consumo da memoria dinamica(2K). 
 *  Quando usamos a funcao F, em vez do texto, ficar alocado em uma variavel global(2K), o texto fica no espaco de
 *  armazenamento de programas(32K), e a funcao F cria um ponteiro direcionando o endereco para a variavel.
 *  Neste exemplo caiu de 9%(armaz prog) e 25%(dinamica) para 10% e 9%.
 *************************************************************************************************************************/

String texto;   //em vez de declarar o texto aqui declara no setup
 
                
void setup() {
//cria um ponteiro para texto

    texto = F("Usando a funcao F, nativa da IDE do Arduino, conseguimos reduzir muito o consumo da memoria dinamica(2K)." 
              "Quando usamos a funcao F, em vez do texto, ficar alocado em uma variavel global(2K), o texto fica no espaco de"
              "armazenamento de programas(32K), e a funcao F cria um ponteiro direcionando o endereco para a variavel."
              "Neste exemplo caiu de 9% - 25% para 10% - 9% ");
    
    Serial.begin(9600);
    Serial.print(texto);
 
}

void loop() {
  
}
