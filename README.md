# Firmware Fault-Injection & Recovery Framework

This project simulates a firmware system with:
- Fault injection at named fault points (I/O errors, timeouts, corruption, power loss)
- A/B slot firmware update model with CRC image validation
- Recovery state machine (retry, degrade, rollback)
- Watchdog + event log

## Build
make clean && make

## Run
./build/fw_fault_injection --scenario scenarios/scenario_default.txt

## Scenario file format
Each line:
  <FAULT_POINT> <MODE> <ARG>

Modes:
  off
  once
  count <N>
  prob <0.0-1.0>

Example:
  FLASH_WRITE once
  FLASH_ERASE count 2
  UART_TX prob 0.05
