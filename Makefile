all:

	gcc -I ./src/include -o main src/funcs/utils.c src/funcs/options.c src/funcs/packet.c src/reader_thread.c src/sender.c src/main.c

t:	
	gcc -I ./src/include -o main src/funcs/utils.c src/funcs/options.c src/funcs/packet.c src/reader_thread.c src/sender.c src/main.c
	rustc scripts/listening_serv.rs