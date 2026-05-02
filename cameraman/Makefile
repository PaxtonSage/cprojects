CC := gcc
INCLUDE := -IC:\raylib\raylib\src
LINK := -LC:\raylib\raylib\src -lraylib -lgdi32 -lwinmm
EXE := picture.exe
FILENAME := shutter.c

all:
	@echo Trying to compile yo shit...
	$(CC) -o $(EXE) $(FILENAME) $(INCLUDE) $(LINK) -mwindows
	$(EXE)
	
