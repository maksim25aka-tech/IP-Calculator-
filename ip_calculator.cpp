// ip_calculator.cpp
#include <iostream>
#include <string>
#include <sstream>
#include <cstdint>
#include <cmath>
#include <getopt.h>

using namespace std;

uint32_t ipToNum(const string& ip) {
    stringstream ss(ip);
    string octet;
    uint32_t result = 0;
    while (getline(ss, octet, '.')) {
        result = (result << 8) + stoi(octet);
    }
    return result;
}

string numToIp(uint32_t num) {
    return to_string((num >> 24) & 0xFF) + "." +
           to_string((num >> 16) & 0xFF) + "." +
           to_string((num >> 8) & 0xFF) + "." +
           to_string(num & 0xFF);
}

uint32_t cidrToMask(int prefix) {
    return (~0u << (32 - prefix)) & 0xFFFFFFFF;
}

void calculate(const string& cidr) {
    size_t pos = cidr.find('/');
    if (pos == string::npos) {
        cerr << "Invalid CIDR format. Use IP/prefix.\n";
        exit(1);
    }
    string ip = cidr.substr(0, pos);
    int prefix = stoi(cidr.substr(pos+1));
    if (prefix < 0 || prefix > 32) {
        cerr << "Invalid prefix length.\n";
        exit(1);
    }
    uint32_t ipNum = ipToNum(ip);
    uint32_t maskNum = cidrToMask(prefix);
    uint32_t networkNum = ipNum & maskNum;
    uint32_t broadcastNum = networkNum | (~maskNum);
    uint32_t firstHostNum = networkNum + 1;
    uint32_t lastHostNum = broadcastNum - 1;
    uint32_t total = 1u << (32 - prefix);
    uint32_t usable = total - 2;

    cout << "\n📡 IP Calculator\n";
    cout << "IP Address:    " << ip << "\n";
    cout << "Subnet Mask:   " << numToIp(maskNum) << " (/" << prefix << ")\n";
    cout << "Network:       " << numToIp(networkNum) << "\n";
    cout << "Broadcast:     " << numToIp(broadcastNum) << "\n";
    if (usable > 0) {
        cout << "First Usable:  " << numToIp(firstHostNum) << "\n";
        cout << "Last Usable:   " << numToIp(lastHostNum) << "\n";
    } else {
        cout << "First Usable:  (none)\n";
        cout << "Last Usable:   (none)\n";
    }
    cout << "Total Hosts:   " << total << "\n";
    cout << "Usable Hosts:  " << usable << "\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "Usage: ip_calculator <CIDR>\n";
        return 1;
    }
    calculate(argv[1]);
    return 0;
}
