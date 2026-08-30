#include <Arduino.h>

// Pino responsável por acionar o laser/LED transmissor.
#define PINO_TX 2

// Tempo durante o qual cada bit permanece transmitido.
// O valor de 500 ms facilita a visualização e os testes.
#define TEMPO_BIT_MS 500

// Intervalo entre a transmissão de cada byte.
#define TEMPO_IDLE_MS 1500


/// <summary>
/// Transmite um único bit através do laser/LED.
/// </summary>
/// <param name="bit">Valor lógico do bit que será transmitido.</param>
void enviarBit(bool bit)
{
    digitalWrite(PINO_TX, bit ? HIGH : LOW);
    delay(TEMPO_BIT_MS);
}


/// <summary>
/// Transmite um byte através do laser utilizando um bit de início,
/// oito bits de dados e um bit de parada.
/// </summary>
/// <param name="valor">Valor do byte que será transmitido.</param>
void enviarByte(uint8_t valor)
{
    // O bit de início indica ao receptor que um novo byte será transmitido.
    enviarBit(true);

    // Transmite os oito bits do byte, do mais significativo para o menos significativo.
    for (int i = 7; i >= 0; --i)
    {
        enviarBit((valor >> i) & 0x01);
    }

    // O bit de parada indica o final do byte.
    enviarBit(false);

    // Mantém o laser desligado antes do próximo byte.
    digitalWrite(PINO_TX, LOW);
    delay(TEMPO_IDLE_MS);
}


/// <summary>
/// Verifica se uma sequência contém somente 0 e 1
/// e possui uma quantidade de bits múltipla de 8.
/// </summary>
/// <param name="binario">Sequência binária a ser validada.</param>
/// <returns>True se a sequência for válida; caso contrário, false.</returns>
bool binarioValido(const String &binario)
{
    if (binario.length() == 0 || (binario.length() % 8) != 0)
    {
        return false;
    }

    for (size_t i = 0; i < binario.length(); ++i)
    {
        const char c = binario.charAt(i);

        if (c != '0' && c != '1')
        {
            return false;
        }
    }

    return true;
}


/// <summary>
/// Processa uma sequência binária recebida do C# e transmite
/// seus bytes através do laser.
/// </summary>
/// <param name="binario">Sequência binária da mensagem.</param>
void enviarMensagemBinaria(const String &binario)
{
    if (!binarioValido(binario))
    {
        Serial.println("[TX] ERRO: envie somente 0/1 em grupos de 8 bits.");
        return;
    }

    const size_t totalBytes = binario.length() / 8;

    // A quantidade de bytes é enviada como um único byte para o ESP32.
    if (totalBytes > 255)
    {
        Serial.println("[TX] ERRO: mensagem maior que 255 bytes.");
        return;
    }

    Serial.print("[TX] Bits recebidos: ");
    Serial.print(binario.length());
    Serial.print(" | Enviando ");
    Serial.print(totalBytes);
    Serial.println(" bytes via laser");

    // Primeiro transmite a quantidade de bytes da mensagem.
    enviarByte(static_cast<uint8_t>(totalBytes));

    // Divide a sequência em blocos de 8 bits e transmite cada byte.
    for (size_t i = 0; i < totalBytes; ++i)
    {
        const String bloco = binario.substring(i * 8, i * 8 + 8);

        // Converte o bloco binário para seu valor numérico correspondente.
        const uint8_t valor =
            static_cast<uint8_t>(strtol(bloco.c_str(), nullptr, 2));

        enviarByte(valor);
    }

    Serial.println("[TX] Envio via laser concluido.");
}


/// <summary>
/// Inicializa a comunicação serial e configura o pino do laser como saída.
/// </summary>
void setup()
{
    Serial.begin(115200);

    pinMode(PINO_TX, OUTPUT);
    digitalWrite(PINO_TX, LOW);
}


/// <summary>
/// Aguarda uma sequência binária enviada pelo C# e inicia
/// sua transmissão através do laser.
/// </summary>
void loop()
{
    if (!Serial.available())
    {
        return;
    }

    const String linha = Serial.readStringUntil('\n');

    String binario = linha;
    binario.trim();

    if (binario.length() > 0)
    {
        Serial.print("[TX] Linha bruta recebida (");
        Serial.print(binario.length());
        Serial.print(" chars): ");
        Serial.println(binario);

        enviarMensagemBinaria(binario);
    }
}