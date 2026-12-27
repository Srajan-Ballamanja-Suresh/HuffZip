huffman: compiled/huffman.o compiled/table.o compiled/tree.o compiled/code.o compiled/file.o
	gcc -Wall compiled/huffman.o compiled/table.o compiled/tree.o compiled/code.o compiled/file.o -o huffman

compiled/table.o: includes/table.h table.c
	gcc -Wall -c table.c -o compiled/table.o

compiled/tree.o: tree.c includes/tree.h includes/table.h
	gcc -Wall -c tree.c -o compiled/tree.o

compiled/huffman.o: huffman.c includes/file.h
	gcc -Wall -c huffman.c -o compiled/huffman.o

compiled/code.o: code.c includes/code.h includes/table.h
	gcc -Wall -c code.c -o compiled/code.o

compiled/file.o: file.c includes/file.h includes/table.h includes/code.h includes/tree.h
	gcc -Wall -c file.c -o compiled/file.o