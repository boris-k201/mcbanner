CC=g++
CFLAGS=-c -Wall
LDFLAGS=

SOURCES=mcbanner.cpp
OBJECTS=$(SOURCES:.cpp=.o)
EXECUTABLE=mcbanner

GENSOURCES=generate-patterns.cpp
GENEXECUTABLE=generate-patterns

all: $(SOURCES) $(EXECUTABLE)

gen:
	$(CC) $(CFLAGS) $(GENSOURCES) -o $(GENEXECUTABLE)
clean:
	rm *.o $(EXECUTABLE) $(GENEXECUTABLE)
	
$(EXECUTABLE): $(OBJECTS) 
	$(CC) $(LDFLAGS) $(OBJECTS) -o $@

.cpp.o:
	$(CC) $(CFLAGS) $< -o $@
