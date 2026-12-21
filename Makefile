CC      = gcc
CFLAGS  = -std=c99 -Wall -Wextra -Werror -O2
LDFLAGS = -lm
TARGET  = street_lighting
OBJS    = main.o input.o analysis.o control.o report.o

ifeq ($(OS),Windows_NT)
	EXE = $(TARGET).exe
	CLEAN_CMD = cmd /C "for %f in ($(OBJS) $(EXE)) do @if exist %f del /Q /F %f"
else
	EXE = $(TARGET)
	CLEAN_CMD = rm -f $(OBJS) $(EXE)
endif

.PHONY: all clean

all: $(EXE)

$(EXE): $(OBJS)
	$(CC) $(CFLAGS) -o $(EXE) $(OBJS) $(LDFLAGS)

main.o: main.c common.h input.h analysis.h control.h report.h
	$(CC) $(CFLAGS) -c main.c -o main.o

input.o: input.c input.h common.h
	$(CC) $(CFLAGS) -c input.c -o input.o

analysis.o: analysis.c analysis.h common.h
	$(CC) $(CFLAGS) -c analysis.c -o analysis.o

control.o: control.c control.h analysis.h common.h
	$(CC) $(CFLAGS) -c control.c -o control.o

report.o: report.c report.h common.h
	$(CC) $(CFLAGS) -c report.c -o report.o

clean:
	$(CLEAN_CMD)
