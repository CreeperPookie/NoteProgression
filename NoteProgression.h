#pragma once

#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#include <filesystem>

#include "config/Config.h"
#include "note/Note.h"
#include "note/random/RandomPattern.h"
#include "util/Random.h"

typedef uint8_t byte;

using std::floor;
using std::round;
using std::ceil;
using std::pow;
using std::vector;
using std::string;
using std::cout;
using std::cerr;
using std::cin;

class NoteProgression
{
	enum FadeType
	{
		FADE_NONE,
		FADE_IN,
		FADE_OUT,
		FADE_IN_OUT
	};
public:
	Config config = Config();
	static bool is_argument(const string& argument, const string& base_value);
	static bool is_argument(string argument, std::initializer_list<std::string_view> base_values); // string argument can't be const reference as it's modified to remove the prefix, and must be copied
	template <std::size_t N>
	static bool is_argument(string argument, const char* const (&base_values)[N]);
	static void print_help();
	void print_output(const vector<Note>& notes);
	int parse_arguments(int argument_count, const char** arguments);
	int validate_data();
	[[nodiscard]] Note generate_random_note(Note start, Note end, Instrument instrument, bool random_pitch, const RandomPattern& random_pattern);
	[[nodiscard]] vector<Note> get_note_progression(const Note& segment_start, const Note& segment_end, int segment_length, int& offset);
	void apply_vibrato(vector<Note>& notes);
	void main();
};
