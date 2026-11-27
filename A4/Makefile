CC = gcc
CFLAGS = -Wall -O2
TARGET = pso
SRCS = main.c PSO.c OF.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS) -lm

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean

#note, in order to use this makefile, type ./pso number of variables function_name lowerbound higherbound number_of_particles number_of_iterations
