#pragma once
#include "nbs/NBSConfig.h"
#include "note/NoteConfig.h"
#include "output/OutputConfig.h"
#include "random/RandomConfig.h"
#include "vibrato/VibratoConfig.h"

class Config
{
	int delay = 5000;
	bool delay_modified = false;
	NoteConfig note_config = NoteConfig();
	OutputConfig output_config = OutputConfig();
	VibratoConfig vibrato_config = VibratoConfig();
	RandomConfig random_config = RandomConfig();
	NBSConfig nbs_config = NBSConfig();
public:
	explicit Config() = default;
	[[nodiscard]] int get_delay() const;
	void set_delay(int value);
	[[nodiscard]] bool is_delay_set() const;
	NoteConfig& get_note_config();
	OutputConfig& get_output_config();
	VibratoConfig& get_vibrato_config();
	RandomConfig& get_random_config();
	NBSConfig& get_nbs_config();
};
