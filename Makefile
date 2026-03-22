CC=gcc

SRC=./src/
OUTDIR=./output/
TARGET=$(OUTDIR)/vping

OBJS=main.o ping.o

$(TARGET): $(OBJS)
	@mkdir -p $(OUTDIR)
	$(CC) $(OBJS) -o $(TARGET) -g

main.o: $(SRC)main.c
	$(CC) -c $(SRC)main.c -o main.o

ping.o: $(SRC)ping.c
	$(CC) -c $(SRC)ping.c -o ping.o

clean:
	rm -f $(TARGET) *.o
