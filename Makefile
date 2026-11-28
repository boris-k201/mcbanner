CC=g++
CFLAGS=-c -Wall
LDFLAGS=
SOURCES=mcbanner.cpp
OBJECTS=$(SOURCES:.cpp=.o)
EXECUTABLE=mcbanner

all: $(SOURCES) $(EXECUTABLE)

clean:
	rm *.o $(EXECUTABLE)
	
$(EXECUTABLE): $(OBJECTS) 
	$(CC) $(LDFLAGS) $(OBJECTS) -o $@

.cpp.o:
	$(CC) $(CFLAGS) $< -o $@
