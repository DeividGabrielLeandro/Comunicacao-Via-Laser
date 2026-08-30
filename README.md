# Comunicação Óptica com Arduino, Laser, ESP32 e C#

> Projeto experimental de comunicação óptica capaz de transformar uma mensagem em binário, transmiti-la por um feixe de laser e reconstruí-la no computador conectado ao ESP32.

**Versão:** `v1.0.0`  
**Status:** Projeto concluído  
**Tecnologias:** C#, .NET, Arduino, ESP32 e comunicação serial

---

# Sobre o projeto

Este projeto implementa uma comunicação óptica ponto a ponto entre um Arduino transmissor e um ESP32 receptor.

O usuário digita uma mensagem no programa em C#. O texto é convertido para bytes utilizando UTF-8 e, depois, para uma sequência de bits. Essa sequência é enviada ao Arduino através da comunicação serial.

O Arduino interpreta os bits recebidos e controla um laser ou LED. O feixe luminoso representa os valores binários da mensagem. No outro lado, um sensor de luz conectado ao ESP32 identifica os pulsos luminosos, reconstrói os bytes e envia o resultado pela porta serial para o programa C# decodificador.

O C# receptor interpreta a sequência binária e converte os bytes novamente para o texto original.

Este projeto foi desenvolvido especificamente para esta entrega e está considerado **finalizado**. O código não possui previsão de novas alterações ou continuidade de desenvolvimento.

---

# Demonstração prática

O funcionamento do projeto foi demonstrado em vídeo, mostrando o Arduino transmitindo a mensagem por laser e o ESP32 recebendo o sinal luminoso:

[Assistir à demonstração prática no YouTube](https://youtu.be/H8zstGOGnCA?si=1-6PMu_ZJXcV6cpA)

**Título do vídeo:** *Transmissão de Mensagens por Laser | Projeto de Comunicação Óptica com Arduino*

---

# Funcionamento

```text
Mensagem digitada
        ↓
Codificador C#
        ↓ Comunicação serial
Arduino transmissor
        ↓
Laser ou LED
        ↓ Comunicação óptica
Sensor de luz
        ↓
ESP32 receptor
        ↓ Comunicação serial
Decodificador C#
        ↓
Mensagem reconstruída
```

O transmissor e o receptor podem ser executados em computadores diferentes. Durante os testes, também é possível conectar as duas placas ao mesmo computador, desde que cada uma utilize uma porta serial diferente.

---

# Componentes e ligações

| Componente | Função | Conexão principal |
|---|---|---|
| Arduino | Controla a transmissão dos bits. | Pino digital `D2` para o laser ou LED. |
| Laser ou LED | Emite os pulsos luminosos. | Acionado pelo Arduino. |
| Sensor de luz | Detecta a presença ou ausência do feixe. | Saída analógica no GPIO `34` do ESP32. |
| ESP32 | Reconstrói os bits recebidos. | GPIO `34` como entrada analógica. |
| Computador transmissor | Executa o Codificador C#. | Arduino em `COM8` no ambiente de teste. |
| Computador receptor | Executa o Decodificador C#. | ESP32 em `COM7` no ambiente de teste. |

O sensor deve compartilhar o GND com o ESP32, e a tensão aplicada ao GPIO 34 deve ser compatível com a placa utilizada.

Se for utilizado um diodo laser ou LED sem módulo próprio, não o conecte diretamente ao pino do Arduino sem o circuito adequado de limitação e acionamento. Utilize resistor, transistor ou módulo driver conforme a corrente exigida pelo componente.

> Nunca aponte o laser para os olhos, pessoas, veículos ou aeronaves.

---

# Estrutura do projeto

O repositório é dividido em duas pastas principais, uma para o codificador/transmissor e outra para o decodificador/receptor:

```text
Projeto-Comunicacao-Optica/
│
├── Codificador/
│   ├── ComunicacaoSerial.cs
│   ├── main.cpp
│   └── Program.cs
│
├── Decodificador/
│   ├── ComunicacaoSerial.cs
│   ├── Decodificador.cs
│   ├── main.cpp
│   └── Program.cs
│
├── .gitignore
└── README.md
```

A pasta `Codificador` contém o programa C# que transforma o texto em binário, o arquivo de comunicação serial e o código `main.cpp` do Arduino transmissor.

A pasta `Decodificador` contém o programa C# que recebe e converte os dados, a classe responsável pela reconstrução do texto, o arquivo de comunicação serial e o código `main.cpp` do ESP32 receptor.

---

# Protocolo de transmissão

Cada byte é transmitido pelo laser com um bit de início, oito bits de dados, um bit de parada e um intervalo entre bytes.

| Campo | Estado do laser | Duração |
|---|---|---:|
| Bit de início | Ligado | 500 ms |
| Bits de dados, do bit 7 ao bit 0 | Conforme o valor | 8 × 500 ms |
| Bit de parada | Desligado | 500 ms |
| Intervalo entre bytes | Desligado | 1500 ms |

Antes dos bytes da mensagem, o Arduino transmite um byte contendo a quantidade de bytes do texto. Como esse tamanho é representado por um único byte, a mensagem possui limite de 255 bytes UTF-8.

O protocolo utiliza os seguintes parâmetros principais:

```cpp
#define TEMPO_BIT_MS 500
#define TEMPO_IDLE_MS 1500
```

O tempo de 500 ms foi escolhido para facilitar a visualização e a validação do funcionamento durante o desenvolvimento.

---

# Funcionamento do Codificador

O programa C# do Codificador solicita uma mensagem ao usuário e converte o texto para bytes UTF-8. Cada byte é representado por oito bits e enviado ao Arduino pela porta serial.

Exemplo:

```text
Texto: A
Byte UTF-8: 65
Binário: 01000001
```

No ambiente de teste, o Arduino transmissor utiliza a porta `COM8` e a comunicação serial opera a `115200` baud.

---

# Funcionamento do Decodificador

O ESP32 realiza várias leituras do sensor de luz e calcula uma média para reduzir pequenas oscilações. Nos testes realizados, o laser ligado produziu valores menores no ADC do que o laser desligado.

A configuração utilizada foi:

```cpp
#define PINO_RECEPTOR 34
#define LIMIAR_LASER 3615
#define AMOSTRAS_ADC 10
```

As faixas observadas durante os testes foram aproximadamente:

| Situação | Faixa aproximada do ADC |
|---|---:|
| Laser ligado | 3500–3578 |
| Laser desligado | 3654–3799 |

O ESP32 detecta o início de cada byte, lê os oito bits no centro dos intervalos de tempo, verifica o bit de parada e reconstrói a mensagem. Depois, envia o resultado pela serial no formato:

```text
BINARIO=01000001
RECEPCAO_OK
```

O C# Decodificador lê a porta do ESP32, identifica a linha iniciada por `BINARIO=` e utiliza a classe de conversão para transformar a sequência binária novamente em bytes e texto UTF-8.

---

# Requisitos

Para executar o projeto, são necessários:

* Arduino IDE ou ferramenta equivalente para carregar os códigos nas placas.
* Suporte da placa ESP32 instalado na Arduino IDE.
* .NET SDK para executar os programas C#.
* Arduino conectado ao computador transmissor.
* ESP32 conectado ao computador receptor.
* Laser ou LED conectado ao Arduino.
* Sensor de luz conectado ao GPIO 34 do ESP32.

As portas seriais podem mudar dependendo do computador. No ambiente utilizado durante o desenvolvimento:

| Dispositivo | Porta |
|---|---|
| Arduino transmissor | `COM8` |
| ESP32 receptor | `COM7` |

Para verificar as portas disponíveis no Windows, utilize:

```powershell
[System.IO.Ports.SerialPort]::GetPortNames()
```

---

# Como executar

## Arduino transmissor

Carregue o `main.cpp` da pasta `Codificador` no Arduino. Depois, feche o Monitor Serial da Arduino IDE antes de executar o programa C# Codificador, pois a mesma porta serial não deve ser utilizada simultaneamente por duas aplicações.

## ESP32 receptor

Carregue o `main.cpp` da pasta `Decodificador` no ESP32. Depois, feche o Monitor Serial antes de executar o programa C# Decodificador.

## Decodificador C#

No computador conectado ao ESP32, abra o terminal na pasta do projeto Decodificador e execute:

```powershell
dotnet clean
dotnet run
```

O programa deverá abrir somente a porta do ESP32 e aguardar uma linha `BINARIO=...`.

## Codificador C#

No computador conectado ao Arduino, abra o terminal na pasta do projeto Codificador e execute:

```powershell
dotnet run
```

Digite a mensagem desejada e mantenha o feixe alinhado com o sensor durante a transmissão.

Para uma mensagem de teste, utilize:

```text
A
```

O resultado esperado no Decodificador será semelhante a:

```text
Binário reconstruído: 01000001
Bytes: 65
Texto recebido: A
```

---

# Limitações do projeto

A comunicação utiliza 500 ms por bit, portanto a transmissão é intencionalmente lenta. O sistema também depende do alinhamento físico do laser, das condições de iluminação e da estabilidade do sensor.

O protocolo possui limite de 255 bytes por mensagem e não implementa checksum, correção de erros ou retransmissão automática. Essas características fazem parte das limitações da versão final apresentada neste repositório.

---

# Conhecimentos aplicados

O desenvolvimento deste projeto envolveu a aplicação prática de conceitos de:

* Conversão de texto UTF-8 para bytes.
* Representação binária de dados.
* Comunicação serial com C# e microcontroladores.
* Controle de saída digital no Arduino.
* Leitura analógica com o ESP32.
* Filtragem de leituras por média.
* Detecção por limiar.
* Sincronização temporal de sinais.
* Comunicação óptica ponto a ponto.
* Organização de projetos em C#.
* Documentação de código.
* Uso do Git e do GitHub.

---

# Considerações finais

Este projeto demonstra um enlace digital completo utilizando luz como meio de transmissão. A mensagem é codificada, enviada pelo Arduino através do laser, detectada pelo sensor conectado ao ESP32, reconstruída em binário e finalmente convertida novamente para texto no C#.

O projeto foi concluído como uma implementação experimental e educacional, cumprindo o objetivo de demonstrar a transmissão prática de mensagens por laser entre um Arduino e um ESP32.

---

# Licença

Este projeto foi desenvolvido para fins educacionais e experimentais. Caso seja necessário distribuir o código sob uma licença específica, adicione ao repositório o arquivo de licença correspondente.

---

# Referências

A implementação utiliza a classe `SerialPort` do .NET para a comunicação serial [1], a comunicação serial documentada pelo Arduino [2], a leitura ADC disponibilizada pelo Arduino-ESP32 [3] e a codificação UTF-8 definida no padrão Unicode [4].

[1]: https://learn.microsoft.com/en-us/dotnet/api/system.io.ports.serialport "Classe SerialPort — Microsoft Learn"

[2]: https://www.arduino.cc/en/Reference/serial "Serial — Arduino Documentation"

[3]: https://docs.espressif.com/projects/arduino-esp32/en/latest/api/adc.html "ADC — Arduino-ESP32 Documentation"

[4]: https://www.rfc-editor.org/info/rfc3629 "RFC 3629 — UTF-8, a transformation format of ISO 10646"
