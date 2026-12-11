CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g
LDLIBS   = -lUnitTest++

APP      = beta_app
TEST     = test_beta

APP_SRC  = main.cpp modeBetaCipher.cpp
TEST_SRC = test_beta.cpp modeBetaCipher.cpp

all: $(APP) $(TEST)

$(APP): $(APP_SRC) modeBetaCipher.h
	$(CXX) $(CXXFLAGS) $(APP_SRC) -o $@

$(TEST): $(TEST_SRC) modeBetaCipher.h
	$(CXX) $(CXXFLAGS) $(TEST_SRC) -o $@ $(LDLIBS)

test: $(TEST)
	./$(TEST)

doc:
	doxygen Doxyfile

clean:
	rm -f $(APP) $(TEST)

.PHONY: all test doc clean
