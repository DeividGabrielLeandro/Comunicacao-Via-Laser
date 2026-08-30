using System;
using System.Text;
using BinarioConversor;

Console.OutputEncoding = Encoding.UTF8;

// Inicializa a comunicação serial com o ESP32 receptor.
Comunicacao.Conectar();

Console.WriteLine(">>> Decodificador conectado ao ESP32 na COM7. <<<");
Console.WriteLine(">>> Aguardando uma linha BINARIO=... <<<\n");

while (true)
{
    string? linha = Comunicacao.LerResposta();

    if (string.IsNullOrWhiteSpace(linha))
    {
        continue;
    }

    // O ESP32 envia mensagens de diagnóstico e o payload.
    // Somente a linha "BINARIO=" contém os dados da mensagem.
    if (!linha.StartsWith("BINARIO=", StringComparison.Ordinal))
    {
        Console.WriteLine($"[ESP32] {linha}");
        continue;
    }

    string bits = linha.Substring("BINARIO=".Length);

    if (!EhBinarioValido(bits) || bits.Length % 8 != 0)
    {
        Console.WriteLine($"[ERRO] Payload binário inválido: {bits}");
        continue;
    }

    // Reconstrói os bytes e converte o resultado para texto.
    Binairo.BinarioTextoContinuo(bits);

    Console.WriteLine();
}


/// <summary>
/// Verifica se uma sequência contém somente os caracteres 0 e 1.
/// </summary>
/// <param name="bits">Sequência binária que será validada.</param>
/// <returns>
/// True quando a sequência contém somente 0 e 1.
/// </returns>
static bool EhBinarioValido(string bits)
{
    if (bits.Length == 0)
    {
        return false;
    }

    foreach (char caractere in bits)
    {
        if (caractere != '0' && caractere != '1')
        {
            return false;
        }
    }

    return true;
}