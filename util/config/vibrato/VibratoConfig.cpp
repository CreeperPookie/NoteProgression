#include "VibratoConfig.h"

int VibratoConfig::get_amount() const
{
	return amount;
}

void VibratoConfig::set_amount(const int amount)
{
	this->amount = amount;
}

int VibratoConfig::get_fade_distance() const
{
	return fade_distance;
}

void VibratoConfig::set_fade_distance(const int fade_distance)
{
	this->fade_distance = fade_distance;
}

VibratoMode VibratoConfig::get_start_mode() const
{
	return start_mode;
}

void VibratoConfig::set_start_mode(const VibratoMode mode)
{
	this->start_mode = mode;
}

VibratoMode VibratoConfig::get_direction() const
{
	return direction;
}

void VibratoConfig::set_direction(const VibratoMode mode)
{
	this->direction = mode;
}
