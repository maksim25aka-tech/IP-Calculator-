// ip_calculator.js
#!/usr/bin/env node
const net = require('net');

function ipToNum(ip) {
    return ip.split('.').reduce((acc, oct) => (acc << 8) + parseInt(oct), 0) >>> 0;
}

function numToIp(num) {
    return [(num >>> 24) & 255, (num >>> 16) & 255, (num >>> 8) & 255, num & 255].join('.');
}

function cidrToMask(prefix) {
    const mask = ~0 << (32 - prefix);
    return mask >>> 0;
}

function calculate(cidr) {
    let parts = cidr.split('/');
    if (parts.length !== 2) {
        console.error("Invalid CIDR format. Use IP/prefix.");
        process.exit(1);
    }
    const ip = parts[0];
    const prefix = parseInt(parts[1]);
    if (isNaN(prefix) || prefix < 0 || prefix > 32) {
        console.error("Invalid prefix length.");
        process.exit(1);
    }
    const ipNum = ipToNum(ip);
    const maskNum = cidrToMask(prefix);
    const networkNum = ipNum & maskNum;
    const broadcastNum = networkNum | (~maskNum >>> 0);
    const firstHostNum = networkNum + 1;
    const lastHostNum = broadcastNum - 1;
    const total = Math.pow(2, 32 - prefix);
    const usable = total - 2;

    console.log("\n📡 IP Calculator");
    console.log(`IP Address:    ${ip}`);
    console.log(`Subnet Mask:   ${numToIp(maskNum)} (/${prefix})`);
    console.log(`Network:       ${numToIp(networkNum)}`);
    console.log(`Broadcast:     ${numToIp(broadcastNum)}`);
    if (usable > 0) {
        console.log(`First Usable:  ${numToIp(firstHostNum)}`);
        console.log(`Last Usable:   ${numToIp(lastHostNum)}`);
    } else {
        console.log("First Usable:  (none)");
        console.log("Last Usable:   (none)");
    }
    console.log(`Total Hosts:   ${total}`);
    console.log(`Usable Hosts:  ${usable}`);
}

const args = process.argv.slice(2);
if (args.length === 0) {
    console.log("Usage: node ip_calculator.js <CIDR>");
    process.exit(1);
}
calculate(args[0]);
