 IP Calculator — Multi‑Language Network Range Analyzer
8 languages, one powerful IP calculator – analyze IPv4 addresses, subnet masks, CIDR notation, and compute network ranges, broadcast addresses, usable hosts, and more – right from your terminal.

✨ Features
🔢 Parse CIDR – e.g., 192.168.1.0/24 or 10.0.0.0/16

📐 Calculate network & broadcast addresses

📋 Show first and last usable host addresses

🔢 Display subnet mask in decimal and binary

👥 Count total and usable hosts

📁 Batch mode – process a list of CIDRs from a file (optional)

🎨 Colorized output (where supported)

📊 Show IP ranges in different formats (decimal, hex, binary)

🧰 Supported Languages & Files
Language	File
Python	ip_calculator.py
Go	ip_calculator.go
JavaScript (Node)	ip_calculator.js
Ruby	ip_calculator.rb
PHP	ip_calculator.php
Java	IPCalculator.java
C#	IPCalculator.cs
C++	ip_calculator.cpp
🚀 Common Usage
All implementations follow the same CLI pattern:

bash
# Calculate from CIDR notation
<command> 192.168.1.0/24

# Calculate from IP and mask separately
<command> 192.168.1.10 255.255.255.0

# Show binary output (optional)
<command> 10.0.0.0/16 --binary
Arguments:

cidr – CIDR notation (e.g., 192.168.1.0/24)

ip mask – IP address and subnet mask separated by space

--binary – show binary representation of addresses

📸 Example Output
text
📡 IP Calculator
IP Address:    192.168.1.0
Subnet Mask:   255.255.255.0 (24)
Network:       192.168.1.0
Broadcast:     192.168.1.255
First Usable:  192.168.1.1
Last Usable:   192.168.1.254
Total Hosts:   256
Usable Hosts:  254
📁 Repository Structure
text
.
├── README.md
├── python/
│   └── ip_calculator.py
├── go/
│   └── ip_calculator.go
├── javascript/
│   └── ip_calculator.js
├── ruby/
│   └── ip_calculator.rb
├── php/
│   └── ip_calculator.php
├── java/
│   └── IPCalculator.java
├── csharp/
│   └── IPCalculator.cs
└── cpp/
    └── ip_calculator.cpp
