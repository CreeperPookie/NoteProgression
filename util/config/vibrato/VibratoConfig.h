#pragma once
#include "enums/VibratoMode.h"

class VibratoConfig
{
	int amount = 0;
	int fade_distance = 0;
	VibratoMode start_mode = VibratoMode::POSITIVE;
	VibratoMode direction = VibratoMode::BIDIRECTIONAL;
public:
	explicit VibratoConfig() = default;
	[[nodiscard]] int get_amount() const;
	void set_amount(int amount);
	[[nodiscard]] int get_fade_distance() const;
	void set_fade_distance(int fade_distance);
	[[nodiscard]] VibratoMode get_start_mode() const;
	void set_start_mode(VibratoMode mode);
	[[nodiscard]] VibratoMode get_direction() const;
	void set_direction(VibratoMode mode);
};
