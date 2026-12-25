# Build with: make        Run with: make run        Clean with: make clean
CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -g
LDLIBS  = -lm
TARGET  = sensor_app
OBJS    = main.o stats.o sensor.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@ $(LDLIBS)

# pattern rule: any .o is built from the .c with the same name
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# header dependencies: rebuild when a header changes
main.o: stats.h sensor.h
stats.o: stats.h
sensor.o: sensor.h

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all run clean
