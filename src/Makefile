# CS 5330 - Project 1 Makefile
# macOS Apple Silicon with Homebrew OpenCV + ONNX Runtime

CC = clang++
CFLAGS = -std=c++17 -Wall -O2
INCDIR = ../include

# OpenCV flags
CVFLAGS = $(shell pkg-config --cflags opencv4)
CVLIBS = $(shell pkg-config --libs opencv4)

# ONNX Runtime flags (local install)
ORTDIR = ../../../onnxruntime-osx-arm64-1.17.1
ORTFLAGS = -I$(ORTDIR)/include
ORTLIBS = -L$(ORTDIR)/lib -lonnxruntime -Wl,-rpath,$(ORTDIR)/lib

CFLAGS += $(CVFLAGS) $(ORTFLAGS) -I$(INCDIR)
LDFLAGS = $(CVLIBS) $(ORTLIBS)

BINDIR = ../bin

# Rules
imgDisplay: imgDisplay.o
	$(CC) $^ -o $(BINDIR)/$@ $(LDFLAGS)

vid: vidDisplay.o filters.o faceDetect.o
	$(CC) $^ -o $(BINDIR)/$@ $(LDFLAGS)

da2test: da2-example.o
	$(CC) $^ -o $(BINDIR)/$@ $(LDFLAGS)

da2video: da2-video.o
	$(CC) $^ -o $(BINDIR)/$@ $(LDFLAGS)

# Pattern rule for .o files
%.o: %.cpp
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o $(BINDIR)/*

.PHONY: clean
