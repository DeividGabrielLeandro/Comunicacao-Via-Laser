namespace Codificador;

using System.IO.Ports;
using System.Threading;

/// <summary>
/// Gerencia a comunicação serial entre o sistema em C# e o Arduino transmissor.
/// </summary>
public static class Comunicacao
{
    private static readonly SerialPort serial = new SerialPort("COM8", 115200)
    {
        DtrEnable = false,
        RtsEnable = false,
        ReadTimeout = 3000
    };

    /// <summary>
    /// Abre a porta serial e inicia a comunicação com o Arduino.
    /// </summary>
    public static void Conectar()
    {
        if (!serial.IsOpen)
        {
            serial.Open();

            // Aguarda a inicialização do Arduino após abrir a porta serial.
            Thread.Sleep(2000);
        }
    }

    /// <summary>
    /// Envia uma mensagem para o Arduino através da porta serial.
    /// </summary>
    /// <param name="mensagem">Mensagem que será enviada.</param>
    public static void Enviar(string mensagem)
    {
        if (serial.IsOpen)
        {
            serial.DiscardInBuffer();
            serial.WriteLine(mensagem);
        }
    }

    /// <summary>
    /// Lê uma resposta enviada pelo Arduino através da porta serial.
    /// </summary>
    /// <returns>
    /// Retorna a mensagem recebida, null em caso de timeout ou erro,
    /// ou uma string vazia caso a porta esteja fechada.
    /// </returns>
    public static string LerResposta()
    {
        if (!serial.IsOpen)
        {
            return string.Empty;
        }

        try
        {
            return serial.ReadLine()?.Trim()!;
        }
        catch (TimeoutException)
        {
            return null!;
        }
        catch (Exception ex)
        {
            Console.WriteLine($"[ERRO SERIAL]: {ex.Message}");
            return null!;
        }
    }

    /// <summary>
    /// Lê uma linha recebida através da porta serial.
    /// </summary>
    /// <returns>Mensagem recebida pela porta serial.</returns>
    public static string Ler()
    {
        return serial.ReadLine();
    }

    /// <summary>
    /// Fecha a porta serial e encerra a comunicação com o Arduino.
    /// </summary>
    public static void Desconectar()
    {
        if (serial.IsOpen)
        {
            serial.Close();
        }
    }
}