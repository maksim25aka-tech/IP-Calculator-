// IPCalculator.java
public class IPCalculator {
    public static long ipToNum(String ip) {
        String[] parts = ip.split("\\.");
        long result = 0;
        for (String p : parts) {
            result = (result << 8) + Long.parseLong(p);
        }
        return result;
    }

    public static String numToIp(long num) {
        return ((num >> 24) & 0xFF) + "." + ((num >> 16) & 0xFF) + "." + ((num >> 8) & 0xFF) + "." + (num & 0xFF);
    }

    public static long cidrToMask(int prefix) {
        return (~0L << (32 - prefix)) & 0xFFFFFFFFL;
    }

    public static void calculate(String cidr) {
        String[] parts = cidr.split("/");
        if (parts.length != 2) {
            System.err.println("Invalid CIDR format. Use IP/prefix.");
            System.exit(1);
        }
        String ip = parts[0];
        int prefix;
        try {
            prefix = Integer.parseInt(parts[1]);
        } catch (NumberFormatException e) {
            System.err.println("Invalid prefix.");
            System.exit(1);
            return;
        }
        if (prefix < 0 || prefix > 32) {
            System.err.println("Invalid prefix length.");
            System.exit(1);
        }
        long ipNum = ipToNum(ip);
        long maskNum = cidrToMask(prefix);
        long networkNum = ipNum & maskNum;
        long broadcastNum = networkNum | (~maskNum & 0xFFFFFFFFL);
        long firstHostNum = networkNum + 1;
        long lastHostNum = broadcastNum - 1;
        long total = 1L << (32 - prefix);
        long usable = total - 2;

        System.out.println("\n📡 IP Calculator");
        System.out.println("IP Address:    " + ip);
        System.out.println("Subnet Mask:   " + numToIp(maskNum) + " (/" + prefix + ")");
        System.out.println("Network:       " + numToIp(networkNum));
        System.out.println("Broadcast:     " + numToIp(broadcastNum));
        if (usable > 0) {
            System.out.println("First Usable:  " + numToIp(firstHostNum));
            System.out.println("Last Usable:   " + numToIp(lastHostNum));
        } else {
            System.out.println("First Usable:  (none)");
            System.out.println("Last Usable:   (none)");
        }
        System.out.println("Total Hosts:   " + total);
        System.out.println("Usable Hosts:  " + usable);
    }

    public static void main(String[] args) {
        if (args.length < 1) {
            System.out.println("Usage: java IPCalculator <CIDR>");
            System.exit(1);
        }
        calculate(args[0]);
    }
}
