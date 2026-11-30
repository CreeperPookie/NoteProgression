#include "NBSConfig.h"

bool NBSConfig::is_enabled() const
{
	return version >= 0;
}

int NBSConfig::get_nbs_version() const
{
	return version;
}

void NBSConfig::set_nbs_version(const int version)
{
	this->version = version;
}

int NBSConfig::get_custom_instrument_index() const
{
	return custom_instrument_index;
}

void NBSConfig::set_custom_instrument_index(const int custom_instrument_index)
{
	this->custom_instrument_index = custom_instrument_index;
}
