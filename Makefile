CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
TARGET = gitlite
SRCDIR = .
CMDDIR = commands

SOURCES = $(SRCDIR)/main.cpp $(SRCDIR)/common.cpp \
          $(CMDDIR)/init.cpp $(CMDDIR)/add.cpp $(CMDDIR)/commit.cpp \
          $(CMDDIR)/log.cpp $(CMDDIR)/status.cpp $(CMDDIR)/help.cpp \
          $(CMDDIR)/diff.cpp $(CMDDIR)/revert.cpp

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES)

clean:
	rm -f $(TARGET)
	rm -rf .gitlite

.PHONY: clean
