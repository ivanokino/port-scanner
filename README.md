# port-scanner

TCP SYN port scanner written in C using raw sockets.

For Linux, requires root privileges cuz of raw socket. 
To build:
```bash
make
./main -h
sudo ./main <ip> -p <start_port>-<end_port>
```