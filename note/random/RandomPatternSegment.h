#pragma once
#include "Note.h"
#include "../enums/NoteType.h"

class RandomPatternSegment
{
	bool excluding = false;
	bool is_octave_set = false;
	NoteType note_type = NoteType::_;
	int octave = 0;
public:
	RandomPatternSegment(std::string segment);
	[[nodiscard]] bool excludes() const;
	[[nodiscard]] bool has_octave() const;
	[[nodiscard]] NoteType get_note_type() const;
	[[nodiscard]] int get_octave() const;
	[[nodiscard]] bool matches(const Note& note) const;
};
