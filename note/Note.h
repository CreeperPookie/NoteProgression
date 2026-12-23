#pragma once

#include <fstream>
#include <string>

#include "enums/Instrument.h"
#include "enums/NoteType.h"

using std::string;
using std::endl;

class Note
{
	NoteType note_type { "C" };
	Instrument instrument = Instrument::PLING;
	int octave = 4;
	int cents = 0;
public:
	Note();
	explicit Note(string note);
	explicit Note(string note, const Instrument& instrument);
	explicit Note(int key);
	static Note invalid;
	[[nodiscard]] bool is_valid() const;
	[[nodiscard]] bool is_invalid() const;
	[[nodiscard]] NoteType get_note_type() const;
	void decrease_note();
	void increase_note();
	[[nodiscard]] Instrument get_instrument() const;
	void set_instrument(const Instrument& instrument);
	[[nodiscard]] int get_octave() const;
	void set_octave(int octave);
	[[nodiscard]] int get_cents() const;
	void set_cents(int cents);
	void offset_cents(int cents);
	void round_cents();
	[[nodiscard]] double get_velocity() const;
	void set_velocity(double velocity);
	[[nodiscard]] int get_id() const;
	[[nodiscard]] Note clone() const;
	[[nodiscard]] string to_string() const;
	[[nodiscard]] double compare(const Note& note) const;
	[[nodiscard]] bool equals(const Note& note) const;
	[[nodiscard]] bool equals_ignore_pitch(const Note& note) const;

	//bool operator<(Note note);
	//bool operator>(Note note);
	std::strong_ordering operator<=>(const Note& note) const;
	bool operator==(const Note& note) const;
};
