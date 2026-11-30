#pragma once

#include <cstdint>
#include <fstream>

#include "Note.h"
#include "NoteProgression.h"

typedef uint8_t byte;

class NBSFile
{
	Config* config;
	std::ofstream stream;
	int version;
	short layer_count;
	int length;
	int custom_instrument_index;
public:
	explicit NBSFile(Config* config, const std::string& file_path, int version, short layer_count, int length, int custom_instrument_index);
	int get_version() const;
	int get_layer_count() const;
	int get_length() const;
	void write_bool(bool boolean);
	void write_byte(byte $byte);
	void write_short(short $short);
	void write_int(int $int);
	void write_c_string(const char* string);
	void write_string(const std::string& string);
	void flush();
	void close();
	void fill_header();
	void write_note(Note& note, int index);
	void write_notes(const std::vector<Note>& notes, int offset);
	void fill_layer_data();
	void write_custom_instruments(Instrument instrument);
	void save();
};