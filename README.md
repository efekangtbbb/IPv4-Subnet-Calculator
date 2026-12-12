# IPv4-Subnet-Calculator

A lightweight command-line tool written in C to calculate IPv4 subnet masks, network addresses, broadcast addresses, total IPs, and usable host counts from an IPv4 address and CIDR prefix (`/0`–`/32`).

## Features

- Validates IPv4 octets (`0–255`) and CIDR prefix values (`0–32`).
- Computes the subnet mask using bitwise shift operations.
- Calculates the network address and broadcast address.
- Reports total IP addresses and usable host count (including special handling for `/31` and `/32`).

## Build and Run

```bash
gcc -Wall -Wextra subnet_calc.c -o subnet_calc
./subnet_calc
