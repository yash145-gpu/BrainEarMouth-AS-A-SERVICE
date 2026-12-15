# Systems 3 Assignment

**Name:** Yash Shinde  
**Roll No:** MCA 25112041 B25  

Makefile is included.

- **ALGO3:** Multiple Systems + Retry (Type 2: Send only what is dropped using bitmaps)
- **STABLE0:** Basic stable implementation

## Problem
Communication between arbitrary systems in a space.

## Structures / Types (`types.h`)

- **System:** Holds capacities, port number, and file ID sequence.
- **Cirq:** Files (`E2b`, `B2M`, `U2b`, `B2U`) act as file-based circular queues where the first 16 bytes are control data. a producer enqueues data using `PRD()` and a consumer dequeues using `GET()` when circular queue properties are met, so the consumer only reads once the producer is done, handling slow/fast reader-writer issues.
- **Rxlist / Txlist:** Linked list structures for bookkeeping file transfers.
- **BitMap:** Tracks chunk acks.
- **tick(), check():** Monitors items in lists, retransmitting data when a node stays for more than 8 seconds and sending `Rxlist` bitmap ACKs after 3 seconds.

## Postman
- Takes any data type, converts it to a file, sends it in chunks if required, adds an entry to `Txlist`, and sends the header.
- Chunks are reassembled based on their position in the file using `chunksize * seq` (for the last chunk, size is `<= chunksize`).

## Steps to Run

1. Create dirs using the `filer` script:
   ./filer s1 s2 ...

2. make all

3. ./brain directory Port RXcapacity Txcapacity peerfile 
    eg ./brain s1 8000 512 512 peerfile

peer file includes peer ports/capacities,

## In ui:
 default = broadcast
 '@' = private message(needs des port)
 '#' = file transmit (needs des port and src file) 
