#include "NBSFile.h"

#include <cmath>
#include <cstring>
#include <iostream>

#include "Utility.h"
#include "enums/GenerationMode.h"
#include "enums/Panning.h"

using std::cout;
using std::cerr;

NBSFile::NBSFile(Config* config, const std::string& file_path, int version, short layer_count, int length, int custom_instrument_index)
{
	this->config = config;
	this->stream = std::ofstream(file_path.c_str(), std::ios::binary | std::ios::trunc);
	this->version = version;
	this->layer_count = layer_count;
	this->length = length;
	this->custom_instrument_index = custom_instrument_index;
}

int NBSFile::get_version() const
{
	return version;
}

int NBSFile::get_layer_count() const
{
	return layer_count;
}

int NBSFile::get_length() const
{
	return length;
}

void NBSFile::write_bool(const bool boolean)
{
	write_byte(boolean ? static_cast<byte>(1) : static_cast<byte>(0));
}

void NBSFile::write_byte(const byte $byte)
{
	stream << $byte;
}

void NBSFile::write_short(const short $short)
{
	for (int i = 0; i < sizeof(short); i++) write_byte(($short >> (i * 8)) & 0xFF);
}

void NBSFile::write_int(const int $int)
{
	for (int i = 0; i < sizeof(int); i++) write_byte(($int >> (i * 8)) & 0xFF);
}

void NBSFile::write_c_string(const char* string)
{
	if (std::strcmp(string, "") == 0 || std::strcmp(string, "\0") == 0) write_int(0);
	else
	{
		write_int(static_cast<int>(strlen(string)));
		for (int i = 0; i < strlen(string); i++) stream << static_cast<byte>(string[i]);
	}
}

void NBSFile::write_string(const std::string& string)
{
	for (const char $char : string) write_byte(static_cast<byte>($char));
}

void NBSFile::flush()
{
	stream.flush();
}

void NBSFile::close()
{
	stream.close();
}

void NBSFile::fill_header()
{
	write_short(version > 0 ? 0 : static_cast<short>(length)); // Song length in < NBS v5, otherwise *ALWAYS* 0
	if (version >= 1)
	{
		write_byte(version); // Version
		write_byte(Instrument::get_max_instruments(version) + 1); // Vanilla instrument count
	}
	if (version >= 3) write_short(static_cast<short>(length)); // Song length
	write_short(layer_count); // Layer count
	for (int i = 0; i < 4; i++) write_c_string(""); // Song name, song author, song original author, song description
	write_short(1000); // Song tempo, (t/s) / 100
	write_bool(true); // Auto save
	write_byte(1); // Auto save interval
	write_byte(4); // Time signature (x / 4)
	for (int i = 0; i < 3; i++) write_int(0); // Minutes spent, left clicks, right clicks
	write_int(length); // Note blocks added
	write_int(0); // Note blocks removed
	write_c_string(""); // Imported MIDI/Schematic filename
	if (version >= 4)
	{
		write_bool(false); // Looping
		write_byte(0); // Max loop count
		write_short(0); // Loop start tick
	}
}

void NBSFile::write_note(Note& note, const int index)
{
	double extended_semitones = 0;
	bool out_of_range = false;
	if (index == 0)
	{
		write_short(1); // Note on tick 0
		write_short(1); // Note on layer 0
	}
	else
	{
		write_short(0); // No more notes on the current layer
		write_short(1); // 1 note on the next tick
		write_short(1); // Note on layer 0
	}
	write_byte(static_cast<byte>(note.get_instrument() != Instrument::CUSTOM
		                             ? note.get_instrument().get_instrument_id()
		                             : Instrument::MAX_VANILLA + 1 + custom_instrument_index)); // Set instrument
	if (version < 4) note.round_cents();
	NoteConfig& note_config = config->get_note_config();
	const OutputConfig& output_config = config->get_output_config();
	RandomConfig& random_config = config->get_random_config();
	if (!output_config.is_no_output() && output_config.is_debug()) std::cout << (note < Note("C9")) << ", " << (note > Note("C8")) << endl;
	if (!output_config.is_no_output() && output_config.is_debug()) cout << note.to_string() << endl;
	const int id = note.get_id();
	if (note > Note("A-1") && note < Note("A0"))
	{
		if (!output_config.is_no_output() && output_config.is_debug()) cout << "note is in lower extended range" << endl;
		const auto new_note = Note("A0");
		write_byte(new_note.get_id());
		// NBS's note key is limited to 0-87, meaning we have to set to A0/C8 and adjust with pitch
		extended_semitones = new_note.compare(note);
	}
	else if (note < Note("C9") && note > Note("C8"))
	{
		if (!output_config.is_no_output() && output_config.is_debug()) cout << "note is in upper extended range" << endl;
		const auto new_note = Note("C8");
		write_byte(new_note.get_id());
		extended_semitones = new_note.compare(note);
	}
	else if (note < Note("A-1") || note > Note("C9"))
	{
		if (!output_config.is_no_output() && output_config.is_debug()) cout << "id: " << id << endl;
		if (id < 0)
		{
			auto test = Note(id);
			while (test.get_note_type() < NoteType(0)) // A0
			{
				test.set_octave(test.get_octave() + 1);
			}
			write_byte(test.get_id());
		}
		else if (id > 87)
		{
			auto test = Note(id);
			while (test.get_note_type() > NoteType(87)) // C8
			{
				test.set_octave(test.get_octave() - 1);
			}
			write_byte(test.get_id());
		}
		else write_byte(id);
		out_of_range = true;
	}
	else write_byte(id); // Note key
	if (version >= 4)
	{
		byte velocity = 100;
		if (note_config.get_fade_start() != -1 && note_config.get_fade_end() != -1)
		{
			// https://www.desmos.com/calculator/59t9zqhjqe
			if (note_config.get_fade_start() == note_config.get_fade_end()) velocity = note_config.get_fade_end();
			else if (length > 1)
			switch (note_config.get_fade_mode())
			{
				case GenerationMode::LINEAR:
				{
					const int total_length = length - (note_config.includes_end_note() ? 1 : 0);
					velocity = static_cast<byte>(round((-index / static_cast<double>(total_length)) * (note_config.get_fade_start() - note_config.get_fade_end()) + note_config.get_fade_start()));
					break;
				}
				case GenerationMode::QUADRATIC:
				{
					const int total_length = length - (note_config.includes_end_note() ? 1 : 0);
					const double length_square_reciprocal = 1.0 / Utility::square(total_length);
					const int velocity_difference = note_config.get_fade_end() - note_config.get_fade_start();
					if (note_config.is_fade_quadratics_flipped()) velocity = static_cast<byte>(-velocity_difference *
						length_square_reciprocal * Utility::square(index - total_length) + note_config.get_fade_end());
					else velocity = static_cast<byte>(velocity_difference * length_square_reciprocal *
						Utility::square(index) + note_config.get_fade_start());
					break;
				}
				case GenerationMode::RANDOM_NORMAL:
				{
					velocity = random_config.get_random().get_random_int(note_config.get_fade_start(), note_config.get_fade_end());
					break;
				}
				default:
				{
					velocity = note_config.get_fade_end();
				}
			}
		}
		write_byte(velocity); // Note velocity
		byte panning = 100; // Note panning, 100 is perfectly centered
		if (const int total_length = length - (note_config.includes_end_note() ? 1 : 0); note_config.get_panning_mode() != Panning::PAN_NONE && total_length > 0)
		{
			switch (note_config.get_panning_mode())
			{
				case Panning::PAN_LEFT_RIGHT:
					panning = static_cast<byte>(round((index / static_cast<double>(total_length)) * 200));
					break;
				case Panning::PAN_RIGHT_LEFT:
					panning = static_cast<byte>(round((-index / static_cast<double>(total_length)) * 200) + 200);
					break;
				case Panning::PAN_STEREO:
					panning = index % 2 == 0 ? 50 : 150;
					// Alternating from 50 panning left to 50 panning right every tick
					break;
				default:
					panning = 100; // Centered
					break;
			}
		}
		write_byte(panning); // Note panning
		auto new_cents = static_cast<short>(note.get_cents() + (extended_semitones * 100));
		if (new_cents < -1200)
		{
			extended_semitones = -32768;
			new_cents = -1200;
		}
		else if (new_cents > 1200)
		{
			extended_semitones = 32767;
			new_cents = 1200;
		}
		write_short(new_cents); // Note pitch
	}
	if (extended_semitones == -32768 || extended_semitones == 32767) cerr << "Warning: Generated notes' pitch was detected to use more than a 1200 cent offset and was adjusted to fit; note pitch on some notes may not be accurate!" << endl;
	if (out_of_range) cerr << "Warning: Some notes were out of range and have been adjusted to fit within the NBS v5 note key range (A0-C8)" << endl;
}

void NBSFile::write_notes(const std::vector<Note>& notes, const int offset)
{
	for (int index = 0; index < length - offset; index++)
	{
		Note note = notes[index];
		write_note(note, index);
	}
	for (int i = 0; i < 2; i++) write_short(0); // There are no more notes available

}

void NBSFile::fill_layer_data()
{
	for (int i = 0; i < get_layer_count(); i++)
	{
		write_c_string(""); // Layer name
		if (version >= 4) write_bool(false); // Layer lock status
		write_byte(100); // Layer volume
		if (version >= 2) write_byte(100); // Layer panning
	}
}

void NBSFile::write_custom_instruments(const Instrument instrument)
{
	if (instrument != Instrument::CUSTOM) write_byte(0); // Custom instrument count
	else
	{
		write_byte(custom_instrument_index + 1); // Custom instrument count
		for (int i = 0; i < custom_instrument_index + 1; i++) // `<=` should be needed, as the number is actually the index of the instrument
		{
			write_c_string(("Custom " + std::to_string(custom_instrument_index + 1)).c_str()); // Instrument name
			write_c_string(""); // Sound file
			write_byte(45); // Custom instrument key, 45 = F#4
			write_bool(true); // Show playback on NBS piano
		}
	}
}

void NBSFile::save()
{
	flush();
	close();
}
