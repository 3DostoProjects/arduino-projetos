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


---

**Dostoiewsky Carvalho** | [DostoLab Tecnologia LTDA](https://dostolab.com.br)
