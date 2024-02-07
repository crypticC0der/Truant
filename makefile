##
# Project Title
#
# @file
# @version 0.1

build:
	g++ main.cpp CAParse.cpp shader.cpp grammar/*.cpp -lGL -lglfw -lGLEW -lpng -I/usr/include/antlr4-runtime -o automaton -lantlr4-runtime

# end
