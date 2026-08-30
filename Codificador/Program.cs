using System;
using System.Text;
using Codificador;

// Inicializa a comunicação com o Arduino transmissor.
Comunicacao.Conectar();

while (true)
{
    Console.WriteLine("Digite um texto para transformá-lo em binário");

    string texto = Console.ReadLine()!;

    // Impede o envio de uma mensagem vazia.
    if (string.IsNullOrWhiteSpace(texto))
    {
        Console.WriteLine("Texto vazio, digite algo válido.\n");
        continue;
    }

    // Converte o texto em bytes utilizando UTF-8.
    byte[] bytesTexto = Encoding.UTF8.GetBytes(texto);

    StringBuilder resultado = new StringBuilder();

    foreach (byte b in bytesTexto)
    {
        // Cada byte é representado por exatamente 8 bits.
        resultado.Append(Convert.ToString(b, 2).PadLeft(8, '0'));
    }

    string binarioTexto = resultado.ToString();

    Console.WriteLine($"Texto em binário: {binarioTexto}");
    Console.WriteLine(">>> Enviando via laser, aguarde a confirmacao... <<<");

    // Envia a sequência binária para o Arduino através da porta serial.
    Comunicacao.Enviar(binarioTexto);

    string? linha;

    // Aguarda a confirmação do Arduino de que a transmissão terminou.
    do
    {
        linha = Comunicacao.LerResposta();

        if (!string.IsNullOrWhiteSpace(linha))
        {
            Console.WriteLine($"[TX diz]: {linha}");
        }
    }
    while (linha == null || !linha.Contains("concluido"));

    Console.WriteLine(
        ">>> Transmissao via laser CONCLUIDA de verdade. Pressione ENTER para outro texto <<<\n"
    );
}