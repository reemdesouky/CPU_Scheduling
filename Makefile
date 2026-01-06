CXX = g++
SCHEDULER = lab7.cpp
OUT_SCHEDULER = lab7

all: clean build

build:
	$(CXX) $(SCHEDULER) -o $(OUT_SCHEDULER)

clean:
	rm -f $(OUT_SCHEDULER)