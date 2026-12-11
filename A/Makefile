CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g
LDLIBS   = -lUnitTest++

APP      = alpha_app
TEST     = test_alpha

APP_SRC  = main.cpp modAlphaCipher.cpp
TEST_SRC = test_alpha.cpp modAlphaCipher.cpp

all: $(APP) $(TEST)

$(APP): $(APP_SRC) modAlphaCipher.h
	$(CXX) $(CXXFLAGS) $(APP_SRC) -o $@

$(TEST): $(TEST_SRC) modAlphaCipher.h
	$(CXX) $(CXXFLAGS) $(TEST_SRC) -o $@ $(LDLIBS)

test: $(TEST)
	./$(TEST)

doc:
	doxygen Doxyfile

clean:
	rm -f $(APP) $(TEST)

.PHONY: all test doc clean
