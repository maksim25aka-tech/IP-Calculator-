// ip_calculator.go
package main

import (
	"fmt"
	"net"
	"os"
	"strconv"
	"strings"
)

func main() {
	if len(os.Args) < 2 {
		fmt.Println("Usage: ip_calculator <CIDR> or <ip> <mask>")
		os.Exit(1)
	}
	var cidr string
	if len(os.Args) == 2 {
		cidr = os.Args[1]
	} else if len(os.Args) == 3 {
		ip := os.Args[1]
		mask := os.Args[2]
		// Convert mask to CIDR prefix length
		m := net.ParseIP(mask)
		if m == nil {
			fmt.Println("Invalid mask")
			os.Exit(1)
		}
		ones, _ := net.IPMask(m.To4()).Size()
		cidr = fmt.Sprintf("%s/%d", ip, ones)
	} else {
		fmt.Println("Too many arguments")
		os.Exit(1)
	}
	_, ipnet, err := net.ParseCIDR(cidr)
	if err != nil {
		fmt.Println("Error:", err)
		os.Exit(1)
	}
	ip := ipnet.IP
	mask := ipnet.Mask
	ones, bits := mask.Size()
	network := ip.Mask(mask)
	broadcast := make(net.IP, len(network))
	copy(broadcast, network)
	for i := range broadcast {
		broadcast[i] = network[i] | ^mask[i]
	}
	first := make(net.IP, len(network))
	copy(first, network)
	first[len(first)-1]++
	last := make(net.IP, len(broadcast))
	copy(last, broadcast)
	last[len(last)-1]--
	total := 1 << (bits - ones)
	usable := total - 2
	if usable < 0 {
		usable = 0
	}
	fmt.Println("\n📡 IP Calculator")
	fmt.Printf("IP Address:    %s\n", ip)
	fmt.Printf("Subnet Mask:   %s (/%d)\n", net.IP(mask).String(), ones)
	fmt.Printf("Network:       %s\n", network)
	fmt.Printf("Broadcast:     %s\n", broadcast)
	if usable > 0 {
		fmt.Printf("First Usable:  %s\n", first)
		fmt.Printf("Last Usable:   %s\n", last)
	} else {
		fmt.Println("First Usable:  (none)")
		fmt.Println("Last Usable:   (none)")
	}
	fmt.Printf("Total Hosts:   %d\n", total)
	fmt.Printf("Usable Hosts:  %d\n", usable)
}
