#pragma once
#include "Random.h"
#include "random/RandomPattern.h"

class RandomConfig
{
	bool enabled = false;
	Random random = Random();
	RandomPattern pattern = RandomPattern();
	int segment_length = 0;
public:
	explicit RandomConfig() = default;
	[[nodiscard]] Random& get_random();
	[[nodiscard]] bool is_enabled() const;
	void set_enabled(const bool& enabled);
	[[nodiscard]] RandomPattern& get_pattern();
	void set_pattern(const RandomPattern& pattern);
	[[nodiscard]] int get_segment_length() const;
	void set_segment_length(const int& segment_length);
};
