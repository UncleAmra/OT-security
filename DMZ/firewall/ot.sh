#!/bin/sh
# OT zone firewall - run on the PLC / Layer 2 host (Purdue Levels 0-2).
#
# This is the authoritative segmentation control: the PLC accepts Modbus/TCP 5020
# ONLY from the DMZ historian and the local HMI/physics. An IT host - or an
# attacker who has reached only the IT zone - cannot reach the PLC at all.
#
# Edit the three addresses below for your network, then: sudo sh ot.sh
set -e

DMZ_HOST="192.168.29.40"     # DMZ historian relay
HMI_HOST="192.168.29.1"      # Layer 3 HMI
PHYS_HOST="192.168.29.133"   # Layer 1 physics

iptables -F
iptables -P INPUT DROP
iptables -P FORWARD DROP
iptables -P OUTPUT ACCEPT
iptables -A INPUT -i lo -j ACCEPT
iptables -A INPUT -m state --state ESTABLISHED,RELATED -j ACCEPT

# Allow Modbus 5020 only from the known OT/DMZ peers
for host in "$DMZ_HOST" "$HMI_HOST" "$PHYS_HOST"; do
    iptables -A INPUT -p tcp -s "$host" --dport 5020 -j ACCEPT
done

echo "[OT] firewall applied: Modbus 5020 restricted to DMZ / HMI / physics only."
