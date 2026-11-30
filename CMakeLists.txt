cmake_minimum_required(VERSION 3.30)
project(NoteProgression)

include(CTest)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_FLAGS "-fno-builtin-round -O0 ${CMAKE_CXX_FLAGS} -std=c++${CMAKE_CXX_STANDARD}")
set(CMAKE_CXX_STANDARD_LIBRARIES, "-lSDL2")
set(CMAKE_EXE_LINKER_FLAGS "-static-libgcc -static-libstdc++ -static")

include_directories(. note util)

add_executable(NoteProgression
        note/enums/GenerationMode.cpp
        note/enums/GenerationMode.h
        note/enums/Instrument.cpp
        note/enums/Instrument.h
	    note/Note.cpp
	    note/Note.h
        note/enums/NoteType.cpp
        note/enums/NoteType.h
        note/enums/Panning.cpp
        note/enums/Panning.h
		util/NBSFile.cpp
		util/NBSFile.h
	    NoteProgression.cpp
	    NoteProgression.h
        util/Utility.cpp
        util/Utility.h
        util/error/Error.h
        util/error/Error.cpp
        util/Random.cpp
        util/Random.h
        note/random/RandomPattern.cpp
        note/random/RandomPattern.h
        note/random/RandomPatternSegment.cpp
        note/random/RandomPatternSegment.h
		note/enums/VibratoMode.cpp
		note/enums/VibratoMode.h
        util/Constants.h
        util/Constants.h
		util/config/Config.cpp
		util/config/Config.h
		util/config/note/NoteConfig.cpp
		util/config/note/NoteConfig.h
		util/config/output/OutputConfig.cpp
		util/config/output/OutputConfig.h
		util/config/vibrato/VibratoConfig.cpp
		util/config/vibrato/VibratoConfig.h
		util/config/random/RandomConfig.cpp
		util/config/random/RandomConfig.h
		util/config/nbs/NBSConfig.cpp
		util/config/nbs/NBSConfig.h
)

# fix linking errors
target_link_libraries(NoteProgression PRIVATE stdc++ pthread libucrtbase.a)

add_test(NAME NoteProgressionTester
        COMMAND NoteProgressionTester)
set(passRegex "^Success" "^All tests passed!")
set(failRegex "^Error" "^Unable to parse all note tests!")