// IPCalculator.cs
using System;

class IPCalculator
{
    static uint IpToNum(string ip)
    {
        string[] parts = ip.Split('.');
        uint result = 0;
        foreach (string p in parts)
            result = (result << 8) + uint.Parse(p);
        return result;
    }

    static string NumToIp(uint num)
    {
        return ((num >> 24) & 0xFF) + "." + ((num >> 16) & 0xFF) + "." + ((num >> 8) & 0xFF) + "." + (num & 0xFF);
    }

    static uint CidrToMask(int prefix)
    {
        return (~0u << (32 - prefix)) & 0xFFFFFFFF;
    }

    static void Calculate(string cidr)
    {
        string[] parts = cidr.Split('/');
        if (parts.Length != 2)
        {
            Console.Error.WriteLine("Invalid CIDR format. Use IP/prefix.");
            Environment.Exit(1);
        }
        string ip = parts[0];
        int prefix;
        if (!int.TryParse(parts[1], out prefix) || prefix < 0 || prefix > 32)
        {
            Console.Error.WriteLine("Invalid prefix.");
            Environment.Exit(1);
        }
        uint ipNum = IpToNum(ip);
        uint maskNum = CidrToMask(prefix);
        uint networkNum = ipNum & maskNum;
        uint broadcastNum = networkNum | (~maskNum);
        uint firstHostNum = networkNum + 1;
        uint lastHostNum = broadcastNum - 1;
        uint total = 1u << (32 - prefix);
        uint usable = total - 2;

        Console.WriteLine("\n📡 IP Calculator");
        Console.WriteLine($"IP Address:    {ip}");
        Console.WriteLine($"Subnet Mask:   {NumToIp(maskNum)} (/{prefix})");
        Console.WriteLine($"Network:       {NumToIp(networkNum)}");
        Console.WriteLine($"Broadcast:     {NumToIp(broadcastNum)}");
        if (usable > 0)
        {
            Console.WriteLine($"First Usable:  {NumToIp(firstHostNum)}");
            Console.WriteLine($"Last Usable:   {NumToIp(lastHostNum)}");
        }
        else
        {
            Console.WriteLine("First Usable:  (none)");
            Console.WriteLine("Last Usable:   (none)");
        }
        Console.WriteLine($"Total Hosts:   {total}");
        Console.WriteLine($"Usable Hosts:  {usable}");
    }

    static void Main(string[] args)
    {
        if (args.Length < 1)
        {
            Console.WriteLine("Usage: dotnet run -- <CIDR>");
            return;
        }
        Calculate(args[0]);
    }
}
