#!/bin/sh
# IT/OT DMZ firewall - run on the DMZ historian / jump host (Purdue Level 3.5).
#
# The DMZ accepts historian requests from the IT zone, and is the one host
# allowed to open Modbus out to the OT PLC. Nothing in the OT zone initiates
# connections into the DMZ (only its replies, via ESTABLISHED, are allowed).
#
# Edit the addresses below for your network, then: sudo sh dmz.sh
set -e

IT_NET="10.0.0.0/24"         # corporate IT network
PLC_HOST="192.168.29.132"    # OT PLC (Modbus 5020) - used for documentation

iptables -F
iptables -P INPUT DROP
iptables -P FORWARD DROP
iptables -P OUTPUT ACCEPT
iptables -A INPUT -i lo -j ACCEPT
iptables -A INPUT -m state --state ESTABLISHED,RELATED -j ACCEPT

# The IT zone may reach the historian's HTTP port (8086) only
iptables -A INPUT -p tcp -s "$IT_NET" --dport 8086 -j ACCEPT

echo "[DMZ] firewall applied: IT -> historian:8086 allowed; historian -> PLC:5020 ($PLC_HOST) via OUTPUT."
