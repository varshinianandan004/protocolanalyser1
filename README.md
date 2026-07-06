# protocolanalyser1
A multithreaded C protocol analyzer that decodes real-time **LoRa, CAN, I2C, and UART** 
traffic using a custom ring buffer, processing 5,000+ packets with sub-5ms latency.

## Features
- Decodes LoRa, CAN, I2C, and UART protocols
- Multithreaded for concurrent stream processing
- Custom ring buffer for efficient, low-overhead buffering
- Sub-5ms decode latency at 5,000+ packet throughput

## Project Structure
protocolanalyzer/
├── main.c          # Entry point, thread management, and program flow
├── analyzer        # Core analysis engine
├── protocols.c/h   # Protocol-specific parsing/decoding logic (LoRa, CAN, I2C, UART)
├── ringbuf.c/h     # Thread-safe ring buffer implementation
└── Makefile        # Build configuration

## Working
Data ingestion: Incoming traffic is captured and written into a thread-safe ring buffer, decoupling data arrival from processing.
Concurrent decoding: Dedicated threads pull from the buffer and decode frames according to the target protocol's format (LoRa, CAN, I2C, or UART).
Low-latency output: Decoded packets are processed and output with sub-5ms latency, even under sustained load of 5,000+ packets.


## Build & Run
```bash
make
./analyzer [input_source]
```
