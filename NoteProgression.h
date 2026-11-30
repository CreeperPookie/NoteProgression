#pragma once

#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#include <filesystem>

#include "OutputData.h"
#include "config/Config.h"
#include "note/Note.h"
#include "note/random/RandomData.h"
#include "note/random/RandomPattern.h"
#include "util/Random.h"

using std::cerr;

enum FadeType
{
	FADE_NONE,
	FADE_IN,
	FADE_OUT,
	FADE_IN_OUT
};

using std::floor;
using std::round;
using std::ceil;
using std::pow;
using std::vector;
using std::string;
using std::cout;
using std::cin;

void print_help();
void print_output(const vector<Note>& notes, bool no_output_info = false);
[[nodiscard]] vector<Note> get_note_progression(Note segment_start, Note segment_end, int segment_length, GenerationMode note_mode, bool include_base_note, bool include_end_note,
                                                bool flip_quadratic_functions, const RandomData& random_data, const OutputData& output_data);
	static bool is_argument(const string& argument, const string& base_value);
	static bool is_argument(string argument, std::initializer_list<std::string_view> base_values); // string argument can't be const reference as it's modified to remove the prefix, and must be copied
	[[nodiscard]] Note generate_random_note(Random& random, Note start, Note end, Instrument instrument, bool random_pitch, const RandomPattern& random_pattern);
