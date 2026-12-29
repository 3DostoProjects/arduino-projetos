# Data logger para Excel com Arduino Leonardo

O Arduino se comporta como um teclado e digita as leituras direto na planilha.

## Objetivo

Registrar dados numa planilha sem instalar programa no computador.

## Material

- Arduino Leonardo ou Micro (precisa ter USB nativa)
- LED

## Ligações

| Componente | Pino |
| --- | --- |
| LED | 7 |
| Pausa (ligue ao GND para parar de digitar) | 12 |

## Bibliotecas

Não precisa instalar bibliotecas além das que já vêm com a placa.

## Como usar

1. Ligue o pino 12 ao GND antes de carregar o código. Isso evita que ele digite na hora errada.
2. Abra a pasta do código na Arduino IDE, escolha a placa e a porta e clique em Carregar.
3. Abra o Excel, clique numa célula e solte o pino 12 do GND.

## Créditos

Adaptado do projeto Q0482 do canal [Brincando com Ideias](https://www.youtube.com/brincandocomideias). A pausa e as funções de teclado vêm dele. A minha parte é o registro do estado do LED na planilha.

## Licença

O arquivo [LICENSE](../LICENSE) vale **só para a minha parte** deste projeto. Os trechos de Brincando com Ideias continuam sendo dos seus autores e não estão cobertos por essa licença. Para usar esses trechos fora do estudo, consulte o autor original.

---

**Dostoiewsky Carvalho** | [DostoLab Tecnologia LTDA](https://dostolab.com.br)
