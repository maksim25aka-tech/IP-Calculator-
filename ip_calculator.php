# ip_calculator.php
#!/usr/bin/env php
<?php

function ipToNum($ip) {
    $parts = explode('.', $ip);
    return ($parts[0] << 24) | ($parts[1] << 16) | ($parts[2] << 8) | $parts[3];
}

function numToIp($num) {
    return (($num >> 24) & 255) . '.' . (($num >> 16) & 255) . '.' . (($num >> 8) & 255) . '.' . ($num & 255);
}

function cidrToMask($prefix) {
    return (~0 << (32 - $prefix)) & 0xFFFFFFFF;
}

function calculate($cidr) {
    $parts = explode('/', $cidr);
    if (count($parts) != 2) {
        fwrite(STDERR, "Invalid CIDR format. Use IP/prefix.\n");
        exit(1);
    }
    $ip = $parts[0];
    $prefix = (int)$parts[1];
    if ($prefix < 0 || $prefix > 32) {
        fwrite(STDERR, "Invalid prefix length.\n");
        exit(1);
    }
    $ipNum = ipToNum($ip);
    $maskNum = cidrToMask($prefix);
    $networkNum = $ipNum & $maskNum;
    $broadcastNum = $networkNum | (~$maskNum & 0xFFFFFFFF);
    $firstHostNum = $networkNum + 1;
    $lastHostNum = $broadcastNum - 1;
    $total = pow(2, 32 - $prefix);
    $usable = $total - 2;

    echo "\n📡 IP Calculator\n";
    echo "IP Address:    $ip\n";
    echo "Subnet Mask:   " . numToIp($maskNum) . " (/$prefix)\n";
    echo "Network:       " . numToIp($networkNum) . "\n";
    echo "Broadcast:     " . numToIp($broadcastNum) . "\n";
    if ($usable > 0) {
        echo "First Usable:  " . numToIp($firstHostNum) . "\n";
        echo "Last Usable:   " . numToIp($lastHostNum) . "\n";
    } else {
        echo "First Usable:  (none)\n";
        echo "Last Usable:   (none)\n";
    }
    echo "Total Hosts:   $total\n";
    echo "Usable Hosts:  $usable\n";
}

if ($argc < 2) {
    echo "Usage: php ip_calculator.php <CIDR>\n";
    exit(1);
}
calculate($argv[1]);
?>
