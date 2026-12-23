#pragma once

#include <string>

class Direction
{
public:
	enum DirectionType
	{
		BIDIRECTIONAL,
		POSITIVE,
		NEGATIVE,
		NONE
	};
	Direction() = default;
	constexpr Direction(const DirectionType direction_type) : direction(direction_type) {}
	explicit constexpr operator DirectionType() const { return direction; }
	explicit operator bool() const = delete;
	[[nodiscard]] int get_id() const;
	static Direction get_by_name(std::string name);
	bool operator==(Direction other) const;
	bool operator==(DirectionType other) const;
private:
	DirectionType direction;
};

