#include <algorithm>
#include <stdexcept>
#include "Utility.h"
#include "Direction.h"

int Direction::get_id() const
{
    return direction;
}

Direction Direction::get_by_name(std::string name)
{
    std::ranges::transform(name, name.begin(), toupper);
	Utility::replace_all(name, "-", "_");
	if (name == "POSITIVE") return POSITIVE;
	else if (name == "NEGATIVE") return NEGATIVE;
	else if (name == "NONE") return NONE;
	else throw std::invalid_argument("The inputted direction is not valid	");
}

bool Direction::operator==(const Direction other) const
{
	return direction == other.direction;
}

bool Direction::operator==(const DirectionType other) const
{
	return direction == other;
}
