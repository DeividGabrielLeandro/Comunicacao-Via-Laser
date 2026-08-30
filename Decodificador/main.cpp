#include <Arduino.h>

// Pino analógico conectado ao sensor responsável por detectar o laser.
#define PINO_RECEPTOR 34

// O Arduino transmissor mantém cada bit durante 500 ms.
#define TEMPO_BIT_MS 500UL

// Limite utilizado para diferenciar laser ligado de laser desligado.
//
// Laser ligado: aproximadamente 3500 a 3578
// Laser desligado: aproximadamente 3654 a 3799
#define LIMIAR_LASER 3615

// Quantidade de leituras utilizadas para calcular a média do sensor.
#define AMOSTRAS_ADC 10

// Quantidade de leituras consecutivas necessárias para confirmar
// o início de um novo byte.
#define AMOSTRAS_INICIO 3

// Tempo máximo de espera pelo início de um byte.
#define TIMEOUT_INICIO_MS 15000UL

// Quantidade máxima de bytes permitida por mensagem.
#define MAX_BYTES 255


/// <summary>
/// Realiza várias leituras do sensor e calcula seu valor médio.
/// </summary>
/// <returns>Valor médio obtido pelo ADC do ESP32.</returns>
int lerValorMedio()
{
    long soma = 0;

    for (int i = 0; i < AMOSTRAS_ADC; ++i)
    {
        soma += analogRead(PINO_RECEPTOR);
    }

    return static_cast<int>(soma / AMOSTRAS_ADC);
}


/// <summary>
/// Determina se o laser está ligado com base no valor do sensor.
/// </summary>
/// <param name="valor">Valor obtido através do ADC.</param>
/// <returns>
/// True quando o laser é identificado e false quando está desligado.
/// </returns>
bool laserLigado(int valor)
{
    // Neste sensor a leitura é invertida:
    // valores menores indicam a presença do laser.
    return valor < LIMIAR_LASER;
}


/// <summary>
/// Aguarda até identificar o início de um novo byte transmitido pelo laser.
/// </summary>
/// <returns>
/// True quando o início é identificado ou false caso o tempo limite seja atingido.
/// </returns>
bool aguardarInicioByte()
{
    const unsigned long inicio = millis();
    int amostrasLigado = 0;

    while (millis() - inicio < TIMEOUT_INICIO_MS)
    {
        const int valor = lerValorMedio();

        if (laserLigado(valor))
        {
            ++amostrasLigado;

            if (amostrasLigado >= AMOSTRAS_INICIO)
            {
                return true;
            }
        }
        else
        {
            amostrasLigado = 0;
        }

        delay(3);
    }

    return false;
}


/// <summary>
/// Aguarda até que o relógio interno do ESP32 alcance determinado instante.
/// </summary>
/// <param name="instante">Momento em milissegundos até o qual aguardar.</param>
void aguardarAte(unsigned long instante)
{
    while (static_cast<long>(millis() - instante) < 0)
    {
        delay(1);
    }
}


/// <summary>
/// Recebe um byte transmitido pelo Arduino através do laser.
/// </summary>
/// <param name="resultado">Variável que receberá o byte reconstruído.</param>
/// <returns>
/// True quando o byte foi recebido corretamente e false em caso de erro.
/// </returns>
bool receberByte(uint8_t& resultado)
{
    // Cada byte começa com o laser ligado, indicando o bit de início.
    if (!aguardarInicioByte())
    {
        return false;
    }

    // Ignora o bit de início e posiciona a leitura no centro
    // do primeiro bit de dados.
    unsigned long proximaAmostra =
        millis() + TEMPO_BIT_MS + (TEMPO_BIT_MS / 2);

    uint8_t valorByte = 0;

    for (int indice = 7; indice >= 0; --indice)
    {
        aguardarAte(proximaAmostra);

        const int adc = lerValorMedio();
        const bool bit = laserLigado(adc);

        if (bit)
        {
            valorByte |= static_cast<uint8_t>(1U << indice);
        }

        Serial.print("[RX] bit=");
        Serial.print(7 - indice);
        Serial.print(" adc=");
        Serial.print(adc);
        Serial.print(" valor=");
        Serial.println(bit ? 1 : 0);

        proximaAmostra += TEMPO_BIT_MS;
    }

    // Após os oito bits de dados, o laser deve estar desligado
    // durante o bit de parada.
    aguardarAte(proximaAmostra);

    const int adcStop = lerValorMedio();

    if (laserLigado(adcStop))
    {
        Serial.print("[RX] ERRO_STOP adc=");
        Serial.println(adcStop);

        return false;
    }

    resultado = valorByte;

    return true;
}


/// <summary>
/// Converte um byte para sua representação binária de 8 bits.
/// </summary>
/// <param name="valor">Byte que será convertido.</param>
/// <param name="binario">String que receberá a representação binária.</param>
void byteParaBinario(uint8_t valor, String& binario)
{
    for (int indice = 7; indice >= 0; --indice)
    {
        binario += ((valor >> indice) & 0x01) ? '1' : '0';
    }
}


/// <summary>
/// Recebe uma mensagem completa através do sensor óptico,
/// reconstruindo seus bytes e enviando o resultado pela serial.
/// </summary>
void receberMensagem()
{
    uint8_t quantidadeBytes = 0;

    Serial.println("[RX] Aguardando mensagem...");

    // O primeiro byte informa ao receptor quantos bytes
    // pertencem à mensagem.
    if (!receberByte(quantidadeBytes))
    {
        Serial.println("[RX] Falha ao ler quantidade de bytes.");
        return;
    }

    if (quantidadeBytes == 0 || quantidadeBytes > MAX_BYTES)
    {
        Serial.print("[RX] Tamanho invalido: ");
        Serial.println(quantidadeBytes);
        return;
    }

    String binarioCompleto;

    binarioCompleto.reserve(
        static_cast<unsigned int>(quantidadeBytes) * 8U
    );

    for (uint16_t i = 0; i < quantidadeBytes; ++i)
    {
        uint8_t valorByte = 0;

        if (!receberByte(valorByte))
        {
            Serial.print("[RX] Falha ao ler payload no byte ");
            Serial.println(i);

            return;
        }

        byteParaBinario(valorByte, binarioCompleto);
    }

    // O C# identifica esta linha como o payload da mensagem.
    Serial.print("BINARIO=");
    Serial.println(binarioCompleto);

    Serial.println("RECEPCAO_OK");
}


/// <summary>
/// Inicializa a comunicação serial, o sensor óptico e o ADC.
/// </summary>
void setup()
{
    Serial.begin(115200);

    pinMode(PINO_RECEPTOR, INPUT);

    // Configura o ADC do ESP32 para resolução de 12 bits.
    analogReadResolution(12);

    delay(1000);

    Serial.println("RECEPTOR_PRONTO");
}


/// <summary>
/// Executa continuamente o processo de recepção das mensagens.
/// </summary>
void loop()
{
    receberMensagem();

    delay(20);
}