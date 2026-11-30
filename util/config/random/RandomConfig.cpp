#include "RandomConfig.h"

Random& RandomConfig::get_random()
{
	return random;
}

bool RandomConfig::is_enabled() const
{
	return !pattern.empty() || enabled;
}

void RandomConfig::set_enabled(const bool& enabled)
{
	this->enabled = enabled;
}

RandomPattern& RandomConfig::get_pattern()
{
	return pattern;
}

void RandomConfig::set_pattern(const RandomPattern& pattern)
{
	this->pattern = pattern;
}

int RandomConfig::get_segment_length() const
{
	return segment_length;
}

void RandomConfig::set_segment_length(const int& segment_length)
{
	this->segment_length = segment_length;
}
