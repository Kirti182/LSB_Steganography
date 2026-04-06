CC = gcc
CFLAGS = -Wall -g

all: lsb

lsb: test_encode.o encode.o decode.o
	$(CC) $(CFLAGS) -o lsb test_encode.o encode.o decode.o

test_encode.o: test_encode.c
	$(CC) $(CFLAGS) -c test_encode.c

encode.o: encode.c
	$(CC) $(CFLAGS) -c encode.c

decode.o: decode.c
	$(CC) $(CFLAGS) -c decode.c

clean:
	del /f *.o lsb.exe stego_image.bmp Output.txt