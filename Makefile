all:

	gcc -I ./src/include -o main src/funcs/rand_funcs.c src/funcs/options_parse.c src/funcs/get_utils.c src/funcs/checksum_funcs.c src/funcs/packet_build_funcs.c src/reader_thread.c src/main.c

t:	
	gcc -I ./src/include -o main src/funcs/rand_funcs.c src/funcs/options_parse.c src/funcs/get_utils.c src/funcs/checksum_funcs.c src/funcs/packet_build_funcs.c src/reader_thread.c src/main.c
	rustc scripts/listening_serv.rs