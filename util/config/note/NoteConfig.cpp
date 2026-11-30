#include "NoteConfig.h"

Note NoteConfig::get_start() const
{
	return start;
}

void NoteConfig::set_start(const Note& start)
{
	this->start = start;
}

Note NoteConfig::get_end() const
{
	return end;
}

void NoteConfig::set_end(const Note& end)
{
	this->end = end;
}

int NoteConfig::get_length() const
{
	return length;
}

void NoteConfig::set_length(const int length)
{
	this->length = length;
}

Instrument& NoteConfig::get_instrument()
{
	return instrument;
}

void NoteConfig::set_instrument(const Instrument& instrument)
{
	this->instrument = instrument;
}

int NoteConfig::get_fade_start() const
{
	return fade_start;
}

void NoteConfig::set_fade_start(const int fade_start)
{
	this->fade_start = fade_start;
}

int NoteConfig::get_fade_end() const
{
	return fade_end;
}

void NoteConfig::set_fade_end(const int fade_end)
{
	this->fade_end = fade_end;
}

bool NoteConfig::includes_start_note() const
{
	return include_end_note;
}

void NoteConfig::set_includes_start_note(const bool include_start_note)
{
	this->include_start_note = include_start_note;
}

bool NoteConfig::includes_end_note() const
{
	return include_end_note;
}

void NoteConfig::set_includes_end_note(const bool include_end_note)
{
	this->include_end_note = include_end_note;
}

GenerationMode& NoteConfig::get_note_mode()
{
	return note_mode;
}

void NoteConfig::set_note_mode(const GenerationMode mode)
{
	this->note_mode = mode;
}

GenerationMode& NoteConfig::get_fade_mode()
{
	return fade_mode;
}

void NoteConfig::set_fade_mode(const GenerationMode mode)
{
	this->fade_mode = mode;
}

Panning& NoteConfig::get_panning_mode()
{
	return panning_mode;
}

void NoteConfig::set_panning_mode(const Panning mode)
{
	this->panning_mode = mode;
}

bool NoteConfig::is_note_quadratics_flipped() const
{
	return flip_note_quadratics;
}

void NoteConfig::set_note_quadratics_flipped(const bool flipped)
{
	this->flip_note_quadratics = flipped;
}

bool NoteConfig::is_fade_quadratics_flipped() const
{
	return flip_fade_quadratics;
}

void NoteConfig::set_fade_quadratics_flipped(const bool flipped)
{
	this->flip_note_quadratics = flipped;
}
