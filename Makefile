CXX = g++
CXXFLAGS = -std=c++17 -O2 -Iinclude

BIN_DIR = bin

TARGET = $(BIN_DIR)/tape_sort
TEST_TARGET = $(BIN_DIR)/test_tape

SRC = src/main.cpp
TEST_SRC = tests/test_tape.cpp

all: $(TARGET)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

$(TARGET): $(SRC) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

run: $(TARGET)
	./$(TARGET) \
	$(BIN_DIR)/file_in.bin \
	$(BIN_DIR)/file_out.bin

$(TEST_TARGET): $(TEST_SRC) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $(TEST_TARGET) $(TEST_SRC)

run_test: $(TEST_TARGET)
	./$(TEST_TARGET)

gen_file:

	g++ src/creator_binfile.cpp -o file_in.bin
	./gen_file

clean_gen_file:
	rm -f gen_file

clean:
	rm -f $(TARGET)
	rm -f $(TEST_TARGET)
	rm -rf tmp/