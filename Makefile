# Makefile for Task 2a - Social Media Platform ADT
#Compiles all .c files into a single executable named 'social_platform'

CC = gcc
CFLAGS = -Wall -Wextra -std=c11
OBJ = main.o platform.o post.o comment.o reply.o
TARGET = social_platform

#default target
$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

#individual compilation rules
main.o: main.c platform.h
	$(CC) $(CFLAGS) -c main.c

platform.o: platform.c platform.h post.h comment.h reply.h
	$(CC) $(CFLAGS) -c platform.c

post.o: post.c post.h comment.h
	$(CC) $(CFLAGS) -c post.c

comment.o: comment.c comment.h reply.h
	$(CC) $(CFLAGS) -c comment.c

reply.o: reply.c reply.h
	$(CC) $(CFLAGSmak) -c reply.c

#clean up build files
clean:
	rm -f $(OBJ) $(TARGET)

#run the program after compilation
run: $(TARGET)
	./$(TARGET)