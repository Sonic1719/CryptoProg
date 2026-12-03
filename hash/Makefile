CXX = g++
CXXFLAGS = -Wall -std=c++11
LDFLAGS = -lcrypto++
TARGET = hash_app

all: $(TARGET)

$(TARGET): main.cpp
	$(CXX) $(CXXFLAGS) main.cpp -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET) *.o
