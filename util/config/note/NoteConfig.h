#pragma once

#include "Note.h"
#include "enums/Direction.h"
#include "enums/GenerationMode.h"
#include "enums/Panning.h"

class NoteConfig
{
	Note start = Note::invalid;
	Note end = Note::invalid;
	int length = -1;
	Instrument instrument = Instrument::HARP;
	bool include_start_note = true;
	bool include_end_note = true;
	int fade_start = 100;
	int fade_end = 100;
	GenerationMode note_mode = GenerationMode::LINEAR;
	GenerationMode fade_mode = GenerationMode::LINEAR;
	Panning panning_mode = Panning::PAN_NONE;
	bool flip_note_quadratics = false;
	bool flip_fade_quadratics = false;
public:
	explicit NoteConfig() = default;
	[[nodiscard]] Note& get_start();
	void set_start(const Note& start);
	[[nodiscard]] Note& get_end();
	void set_end(const Note& end);
	[[nodiscard]] int get_length() const;
	void set_length(int length);
	[[nodiscard]] Instrument& get_instrument();
	void set_instrument(const Instrument& instrument);
	[[nodiscard]] int get_fade_start() const;
	void set_fade_start(int fade_start);
	[[nodiscard]] int get_fade_end() const;
	void set_fade_end(int fade_end);
	[[nodiscard]] bool includes_start_note() const;
	void set_includes_start_note(bool include_start_note);
	[[nodiscard]] bool includes_end_note() const;
	void set_includes_end_note(bool include_end_note);
	[[nodiscard]] GenerationMode& get_note_mode();
	void set_note_mode(GenerationMode mode);
	[[nodiscard]] GenerationMode& get_fade_mode();
	void set_fade_mode(GenerationMode mode);
	[[nodiscard]] Panning& get_panning_mode();
	void set_panning_mode(Panning mode);
	[[nodiscard]] bool is_note_quadratics_flipped() const;
	void set_note_quadratics_flipped(bool flipped);
	[[nodiscard]] bool is_fade_quadratics_flipped() const;
	void set_fade_quadratics_flipped(bool flipped);
};

