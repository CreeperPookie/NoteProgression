#include "Config.h"

int Config::get_delay() const
{
	return delay;
}

void Config::set_delay(const int value)
{
	this->delay = value;
	delay_modified = true;
}

bool Config::is_delay_set() const
{
	return delay_modified;
}

NoteConfig& Config::get_note_config()
{
	return note_config;
}

OutputConfig& Config::get_output_config()
{
	return output_config;
}

VibratoConfig& Config::get_vibrato_config()
{
	return vibrato_config;
}

RandomConfig& Config::get_random_config()
{
	return random_config;
}

NBSConfig& Config::get_nbs_config()
{
	return nbs_config;
}
