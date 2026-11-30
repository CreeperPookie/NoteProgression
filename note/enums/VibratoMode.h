#pragma once

#include <string>

class VibratoMode
{
public:
	enum VibratoType
	{
		BIDIRECTIONAL,
		POSITIVE,
		NEGATIVE,
		NONE
	};
	VibratoMode() = default;
	constexpr VibratoMode(const VibratoType vibrato_type) : vibrato_type(vibrato_type) {}
	constexpr operator VibratoType() const { return vibrato_type; }
	explicit operator bool() const = delete;
	[[nodiscard]] int get_vibrato_id() const;
	static VibratoMode get_vibrato_type_by_name(std::string name);
	bool operator==(VibratoMode other_vibrato_mode) const;
	bool operator==(VibratoType other_vibrato_type) const;
private:
	VibratoType vibrato_type;
};

