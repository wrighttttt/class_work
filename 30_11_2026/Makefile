CXXFLAGS += -Wall -Wextra -std=c++14
SOURCES := hw17_12_2026.cpp pod_point.cpp pod_frame.cpp idraw.cpp \
           idraw_pt.cpp idraw_segment.cpp idraw_rectangle.cpp
OBJECTS := $(SOURCES:.cpp=.o)

.PHONY: run clean
run: paint.exe
	./paint.exe

paint.exe: $(OBJECTS)
	$(CXX) $(OBJECTS) -o $@

$(OBJECTS): $(wildcard *.hpp)

clean:
	del /Q paint.exe $(OBJECTS)
