#pragma once

#include <cstdint>
#include <string>

typedef uint8_t byte;

class Instrument
{
public:
	enum InstrumentType
	{
		HARP,
		DOUBLE_BASS,
		BASS_DRUM,
		SNARE,
		CLICK,
		GUITAR,
		FLUTE,
		BELL,
		CHIME,
		XYLOPHONE,
		IRON_XYLOPHONE,
		COW_BELL,
		DIDGERIDOO,
		BIT,
		BANJO,
		PLING,
		TRUMPET,
		EXPOSED_TRUMPET,
		WEATHERED_TRUMPET,
		OXIDIZED_TRUMPET,
		CUSTOM,
		MAX_VANILLA = OXIDIZED_TRUMPET, // comparison only!
		MAX = CUSTOM
	};
	Instrument() = default;
	constexpr Instrument(const InstrumentType instrument_type) : instrument_type(instrument_type) {}
	[[nodiscard]] int get_instrument_id() const;

	static byte get_max_instruments(byte nbs_version);
	static byte get_max_custom_instruments(byte nbs_version);
	static Instrument get_instrument(std::string name);
	bool operator==(Instrument instrument) const;
private:
	InstrumentType instrument_type;
};