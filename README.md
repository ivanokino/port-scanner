
# port-scanner

  

TCP SYN port scanner written in C using raw sockets.

  

For Linux, requires root privileges cuz of raw socket.

To build and use:

```bash

make

./main  -h

sudo  ./main <ip> -p <start_port>-<end_port>

or

sudo  ./main <ip> --all
```

  

## speed modes
```c
enum speed {

VERY_SLOW, // ~54.5 hours for all ports/ -s 0

SLOW, // ~1.5 hours for all ports -s 1

NORMAL, // ~10-12 mins for all ports -s 2

FAST, // ~1 -1.5 mins for all ports -s 3

VERY_FAST // depends only  on the network speed -s 4

};

```