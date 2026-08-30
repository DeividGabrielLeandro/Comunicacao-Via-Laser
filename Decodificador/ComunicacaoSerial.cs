using System;
using System.IO.Ports;
using System.Threading;

namespace BinarioConversor;

/// <summary>
/// Gerencia a comunicação serial entre o sistema em C# e o ESP32 receptor.
/// </summary>
public static class Comunicacao
{
    private static readonly SerialPort serial = new SerialPort("COM7", 115200)
    {
        DtrEnable = false,
        RtsEnable = false,
        ReadTimeout = 10000,
        NewLine = "\n"
    };

    /// <summary>
    /// Abre a porta serial e inicia a comunicação com o ESP32.
    /// </summary>
    public static void Conectar()
    {
        if (!serial.IsOpen)
        {
            try
            {
                serial.Open();

                // Aguarda o ESP32 concluir sua inicialização após a conexão.
                Thread.Sleep(2000);
            }
            catch (Exception ex)
            {
                Console.WriteLine($"[ERRO AO ABRIR PORTA]: {ex.Message}");
                throw;
            }
        }
    }

    /// <summary>
    /// Envia uma mensagem através da porta serial.
    /// </summary>
    /// <param name="mensagem">Mensagem que será enviada para o ESP32.</param>
    public static void Enviar(string mensagem)
    {
        if (serial.IsOpen)
        {
            serial.DiscardInBuffer();
            serial.WriteLine(mensagem);
        }
    }

    /// <summary>
    /// Realiza a leitura de uma mensagem recebida através da porta serial.
    /// </summary>
    /// <returns>
    /// Retorna a mensagem recebida ou null caso não exista uma resposta válida.
    /// </returns>
    public static string Ler()
    {
        return LerResposta()!;
    }

    /// <summary>
    /// Realiza a leitura segura de uma linha enviada pelo ESP32.
    /// </summary>
    /// <returns>
    /// Retorna a mensagem recebida ou null em caso de timeout, erro ou porta fechada.
    /// </returns>
    public static string? LerResposta()
    {
        if (serial == null || !serial.IsOpen)
        {
            return null;
        }

        try
        {
            serial.ReadTimeout = 3000;

            string resposta = serial.ReadLine();

            return resposta.Trim();
        }
        catch (TimeoutException)
        {
            return null;
        }
        catch (Exception ex)
        {
            Console.WriteLine($"[ERRO SERIAL]: {ex.Message}");
            return null;
        }
    }

    /// <summary>
    /// Fecha a porta serial e encerra a comunicação com o ESP32.
    /// </summary>
    public static void Desconectar()
    {
        if (serial.IsOpen)
        {
            serial.Close();
        }
    }
}