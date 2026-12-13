# ============================================================
#  Makefile  –  Build Instructions for Rush Hour
#
#  How to use:
#    make          ->  compile the game (creates ./game)
#    make clean    ->  delete compiled files and start fresh
# ============================================================

# Compiler flags:
#   -g3   -> include debug information (useful for finding bugs)
#   -Wall -> show all compiler warnings
CXXFLAGS = -g3 -w -fmessage-length=0

# Object files produced by compiling each .cpp source file
OBJS = util.o sprite.o text.o game.o

# Libraries the game needs to link against:
#   -lglut  -> GLUT (window creation and input)
#   -lGLU   -> OpenGL Utility Library
#   -lGL    -> OpenGL (core graphics)
#   -lX11   -> X Window System (Linux display)
#   -lfreeimage -> image loading (for ReadImage)
#   -pthread    -> multi-threading support
ifeq ($(OS),Windows_NT)
LIBS = -lfreeglut -lglew32 -lglu32 -lopengl32 -lfreeimage -lgdi32 -lwinmm
else
LIBS = -lglut -lGLU -lGL -lX11 -lfreeimage -pthread
endif

# Name of the final executable
TARGET = game

# Default build target: compile object files, then link into ./game
$(TARGET): $(OBJS)
	$(CXX) -o $(TARGET) $(OBJS) $(LIBS)

all: $(TARGET)

# Remove compiled files so you can do a clean rebuild
clean:
	rm -f $(OBJS) $(TARGET)
