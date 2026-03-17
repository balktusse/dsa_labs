CC = gcc
CFLAGS = -Wall -g

all: Task1.exe Task2.exe

# Target for Task 1
Task1.exe: Lab.4.Task1.c binaryTree.o
	$(CC) $(CFLAGS) -o $@ $^

# Target for Task 2
Task2.exe: Lab.4.Task2.c binaryTree.o load_file.o
	$(CC) $(CFLAGS) -o $@ $^

binaryTree.o: binaryTree.c binaryTree.h
	$(CC) $(CFLAGS) -c -o $@ $<

load_file.o: load_file.c load_file.h
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	$(RM) *.o *.exe