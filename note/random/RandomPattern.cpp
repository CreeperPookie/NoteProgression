#include "RandomPattern.h"

#include <algorithm>

#include "RandomPatternSegment.h"
#include "../../util/Utility.h"

RandomPattern::RandomPattern(const std::string& pattern)
{
	add_segments_from_pattern(pattern);
}

RandomPattern& RandomPattern::operator=(const std::string& new_pattern)
{
	this->segments.clear();
	this->pattern = new_pattern;
	add_segments_from_pattern(new_pattern);
	return *this;
}

bool RandomPattern::empty() const
{
	return pattern.empty();
}

void RandomPattern::add_segments_from_pattern(const std::string& pattern_string)
{
	for (const string& segment : Utility::split(pattern_string, ","))
	{
		try
		{
			this->segments.emplace_back(segment);
		}
		catch (std::invalid_argument &e)
		{
			throw std::invalid_argument("Invalid pattern segment: " + segment);
		}
	}
}

bool RandomPattern::validate_pattern(std::string pattern)
{
	Utility::replace_all(pattern, ";", ",");
	Utility::replace_all(pattern, " ", "");
	if (pattern.find(';') != std::string::npos)
	{
		for (string segment : Utility::split(pattern, ","))
		{
			if (segment.starts_with('!')) segment = segment.substr(1);
			if (string note_type = segment.substr(0, segment.size() >= 2 && segment[1] == '#' ? 2 : 1); !NoteType::validate_note(note_type)) return false;
			try
			{
				auto temp = Note(segment);
			}
			catch (std::invalid_argument &e)
			{
				return false;
			}
		}
	}
	return true;
}

bool RandomPattern::is_allowed(const Note& note) const
{
	if (segments.empty()) return true;
	return std::ranges::any_of(segments, [&](const RandomPatternSegment& segment) {return segment.matches(note);});
}
