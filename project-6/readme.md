# Project 6
This project is an implementation of a virtual instrument playback for a *very* scuffed piano.

## Running
`./build/src/song_compiler <MixFile>`

### Mix Files
Simple structured files for the song to be generated:
```
SongTitle BpmInt
R_Coeff1 TrackFile1
R_Coeff2 TrackFile2
```

### Song Files
They follow a super simple format: `[PitchClass | Modifier | Octave], Duration in beats, Pluck Strength`.

## Dependencies
- CMake
- C/C++ compiler with C++ 20 support

### For testing scripts
- UNIX system with bash

## Build Instructions
To create configure the cmake directory:
``bash
cmake -B build
``
To build the project:
``bash
cmake --build build
``
Then run the binaries generated in the `./build/` directory.
There are also some precompiled mac executables in the executables folder for your convenience.
