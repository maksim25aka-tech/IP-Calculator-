# ip_calculator.rb
#!/usr/bin/env ruby

def ip_to_num(ip)
  ip.split('.').inject(0) { |acc, oct| (acc << 8) + oct.to_i }
end

def num_to_ip(num)
  [ (num >> 24) & 255, (num >> 16) & 255, (num >> 8) & 255, num & 255 ].join('.')
end

def cidr_to_mask(prefix)
  (~0 << (32 - prefix)) & 0xFFFFFFFF
end

def calculate(cidr)
  parts = cidr.split('/')
  if parts.length != 2
    $stderr.puts "Invalid CIDR format. Use IP/prefix."
    exit 1
  end
  ip = parts[0]
  prefix = parts[1].to_i
  if prefix < 0 || prefix > 32
    $stderr.puts "Invalid prefix length."
    exit 1
  end
  ip_num = ip_to_num(ip)
  mask_num = cidr_to_mask(prefix)
  network_num = ip_num & mask_num
  broadcast_num = network_num | (~mask_num & 0xFFFFFFFF)
  first_host_num = network_num + 1
  last_host_num = broadcast_num - 1
  total = 2 ** (32 - prefix)
  usable = total - 2

  puts "\n📡 IP Calculator"
  puts "IP Address:    #{ip}"
  puts "Subnet Mask:   #{num_to_ip(mask_num)} (/#{prefix})"
  puts "Network:       #{num_to_ip(network_num)}"
  puts "Broadcast:     #{num_to_ip(broadcast_num)}"
  if usable > 0
    puts "First Usable:  #{num_to_ip(first_host_num)}"
    puts "Last Usable:   #{num_to_ip(last_host_num)}"
  else
    puts "First Usable:  (none)"
    puts "Last Usable:   (none)"
  end
  puts "Total Hosts:   #{total}"
  puts "Usable Hosts:  #{usable}"
end

if ARGV.empty?
  puts "Usage: ruby ip_calculator.rb <CIDR>"
  exit 1
end
calculate(ARGV[0])
