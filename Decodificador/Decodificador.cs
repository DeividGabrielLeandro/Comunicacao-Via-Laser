using System;
using System.Collections.Generic;
using System.Text;

namespace BinarioConversor;

/// <summary>
/// Realiza a conversão de uma sequência binária para bytes
/// e posteriormente para texto utilizando UTF-8.
/// </summary>
public static class Binairo
{
    /// <summary>
    /// Converte uma sequência binária contínua em bytes e
    /// reconstrói o texto original.
    /// </summary>
    /// <param name="binarioCompleto">
    /// Sequência binária recebida pelo ESP32.
    /// </param>
    public static void BinarioTextoContinuo(string binarioCompleto)
    {
        if (string.IsNullOrWhiteSpace(binarioCompleto))
        {
            Console.WriteLine("[ERRO] Sequência binária vazia.");
            return;
        }

        // Cada byte possui 8 bits, portanto a sequência precisa
        // possuir uma quantidade de bits divisível por 8.
        if (binarioCompleto.Length % 8 != 0)
        {
            Console.WriteLine(
                "[ERRO] A sequência recebida não possui múltiplo de 8 bits."
            );
            return;
        }

        List<byte> bytesList =
            new List<byte>(binarioCompleto.Length / 8);

        for (int i = 0; i < binarioCompleto.Length; i += 8)
        {
            string bloco8Bits = binarioCompleto.Substring(i, 8);

            byte byteValor = Convert.ToByte(bloco8Bits, 2);

            bytesList.Add(byteValor);

            Console.WriteLine(
                $"Bloco: {bloco8Bits} | Byte: {byteValor}"
            );
        }

        // Os bytes recebidos são interpretados novamente como texto UTF-8.
        string textoDecodificado =
            Encoding.UTF8.GetString(bytesList.ToArray());

        Console.WriteLine($"Binário reconstruído: {binarioCompleto}");
        Console.WriteLine($"Bytes: {string.Join(", ", bytesList)}");
        Console.WriteLine($"Texto recebido: {textoDecodificado}");
    }
}