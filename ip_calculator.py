# ip_calculator.py
import sys
import argparse
import ipaddress

def colorize(text, color):
    """Simple color wrapper (optional)."""
    colors = {'red': '\033[91m', 'green': '\033[92m', 'yellow': '\033[93m', 'blue': '\033[94m', 'reset': '\033[0m'}
    return f"{colors.get(color, '')}{text}{colors['reset']}"

def calculate(ip_str):
    try:
        net = ipaddress.ip_network(ip_str, strict=False)
    except ValueError as e:
        print(f"Error: {e}", file=sys.stderr)
        return
    info = {
        'address': net.network_address,
        'netmask': net.netmask,
        'broadcast': net.broadcast_address,
        'hosts': list(net.hosts())
    }
    print(f"\n📡 IP Calculator")
    print(f"IP Address:    {info['address']}")
    print(f"Subnet Mask:   {info['netmask']} (/{net.prefixlen})")
    print(f"Network:       {info['address']}")
    print(f"Broadcast:     {info['broadcast']}")
    if info['hosts']:
        print(f"First Usable:  {info['hosts'][0]}")
        print(f"Last Usable:   {info['hosts'][-1]}")
    else:
        print("First Usable:  (none)")
        print("Last Usable:   (none)")
    print(f"Total Hosts:   {net.num_addresses}")
    print(f"Usable Hosts:  {max(0, net.num_addresses - 2)}")

def main():
    parser = argparse.ArgumentParser(description="IP Calculator")
    parser.add_argument('input', help='CIDR (e.g., 192.168.1.0/24) or "ip mask"')
    parser.add_argument('--binary', action='store_true', help='Show binary representation (not fully implemented)')
    args = parser.parse_args()
    calculate(args.input)

if __name__ == '__main__':
    main()
