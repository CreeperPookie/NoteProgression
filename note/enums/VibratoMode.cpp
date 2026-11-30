#include <algorithm>
#include <stdexcept>
#include "Utility.h"
#include "VibratoMode.h"

int VibratoMode::get_vibrato_id() const
{
    return vibrato_type;
}

VibratoMode VibratoMode::get_vibrato_type_by_name(std::string name)
{
    std::ranges::transform(name, name.begin(), toupper);
	Utility::replace_all(name, "-", "_");
	if (name == "POSITIVE") return POSITIVE;
	else if (name == "NEGATIVE") return NEGATIVE;
	else if (name == "NONE") return NONE;
	else throw std::invalid_argument("The inputted vibrato type does not correspond to a valid vibrato type");
}

bool VibratoMode::operator==(const VibratoMode other_vibrato_mode) const
{
	return vibrato_type == other_vibrato_mode.vibrato_type;
}

bool VibratoMode::operator==(const VibratoType other_vibrato_type) const
{
	return vibrato_type == other_vibrato_type;
}
