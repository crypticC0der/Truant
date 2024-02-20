##
# Project Title
#
# @file
# @version 0.1

build:
	g++ -std=c++23 main.cpp CAParse.cpp shader.cpp pnghandle.cpp globals.cpp \
	grammar/*.cpp \
	-lGL -lglfw -lGLEW -lpng -I/usr/include/antlr4-runtime -lantlr4-runtime \
	-o automaton

# end
