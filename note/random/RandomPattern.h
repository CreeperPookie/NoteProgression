#pragma once
#include <string>
#include <vector>

#include "Note.h"
#include "RandomPatternSegment.h"

using std::string;
using std::vector;

class RandomPattern
{
	vector<RandomPatternSegment> segments;
	string pattern;
public:
	explicit RandomPattern() = default;
	RandomPattern(const string& pattern);
	[[nodiscard]] string get_pattern() const { return pattern; }
	RandomPattern& operator=(const string& new_pattern);
	[[nodiscard]] bool empty() const;
	void add_segments_from_pattern(const string& pattern_string);
	static bool validate_pattern(string pattern);
	[[nodiscard]] bool is_allowed(const Note& note) const;
};
