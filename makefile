CC = gcc
CFLAGS = -Wall
LIBS = -lraylib -lgdi32 -lwinmm -lm
SRC = main.c core.c render.c audio.c extra.c
TARGET = chrono_war

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) $(LIBS)

clean:
	rm -f $(TARGET).exe