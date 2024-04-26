# Truant
Truant is a cellular automaton simulation for the gpu
[the report for it is here](https://git.crypticcoder.co.uk/truant/plain/document/thesis.pdf)

## requirements:
- glew
- antlr4-runtime
- freeglut
- \>64mb vram

## controls:
- navigation via wasd/arrows
- speed up/slow down movement with o and p
- zoom in and out with q and e/+ and -
- reload the loaded a simulation with u
- reset the world with r
- show alt visualisation with y
- enter to type a command
- the only command is "caf <path to .ca file>"
- enter to enter a command
- space/esc to pause
- period to do a single update
- v to disable vsync
- f to display frame rate

## running:
```bash
make
./automaton <path to ca file> 
``` 
