#pragma once
#include "enums/Direction.h"

class VibratoConfig
{
	int amount = 0;
	int fade_distance = 0;
	Direction start_mode = Direction::POSITIVE;
	Direction direction = Direction::BIDIRECTIONAL;
public:
	explicit VibratoConfig() = default;
	[[nodiscard]] int get_amount() const;
	void set_amount(int amount);
	[[nodiscard]] int get_fade_distance() const;
	void set_fade_distance(int fade_distance);
	[[nodiscard]] Direction get_start_direction() const;
	void set_start_direction(Direction mode);
	[[nodiscard]] Direction get_direction() const;
	void set_direction(Direction mode);
};
