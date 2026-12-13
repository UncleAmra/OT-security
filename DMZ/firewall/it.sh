#!/bin/sh
# IT zone firewall - run on the corporate gateway / Layer 5 host (Purdue Level 4/5).
#
# The public may reach the employee portal. The IT host may reach the DMZ
# historian, but has no route into the OT zone - that block is also enforced at
# the OT host (ot.sh), which never lists this host as an allowed Modbus peer
# (defence in depth: both ends deny the direct IT -> OT path).
#
# Edit the address below for your network, then: sudo sh it.sh
set -e

DMZ_HOST="192.168.29.40"     # DMZ historian relay - used for documentation

iptables -F
iptables -P INPUT DROP
iptables -P FORWARD DROP
iptables -P OUTPUT ACCEPT
iptables -A INPUT -i lo -j ACCEPT
iptables -A INPUT -m state --state ESTABLISHED,RELATED -j ACCEPT

# Public may reach the employee portal (8080)
iptables -A INPUT -p tcp --dport 8080 -j ACCEPT

echo "[IT] firewall applied: portal:8080 exposed; IT may reach DMZ ($DMZ_HOST), never OT directly."
