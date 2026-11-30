#include <algorithm>
#include <stdexcept>

#include "Instrument.h"
#include "Utility.h"
#include "util/Constants.h"

int Instrument::get_instrument_id() const
{
	return instrument_type;
}

byte Instrument::get_max_instruments(const byte nbs_version)
{
	switch (nbs_version)
	{
		case LOWEST_SUPPORTED_NBS_VERSION: // currently original NBS, v0
			return 5;
		case 1:
		case 2:
		case 3:
		case 4:
		case 5:
			return 16;
		case HIGHEST_SUPPORTED_NBS_VERSION: return CUSTOM; // currently NBS 6; CUSTOM is
		default:
			return 0;
	}
}

byte Instrument::get_max_custom_instruments(const byte nbs_version)
{
	switch (nbs_version)
	{
		case LOWEST_SUPPORTED_NBS_VERSION: return 255 - 9; // NBS v0 was hard coded at 10 vanilla instruments
		case 1:
		case 2:
		case 3:
		case 4: return 18;
		case 5:
		case HIGHEST_SUPPORTED_NBS_VERSION: return 240; // currently v6
		default: return 0;
	}
}

Instrument Instrument::get_instrument(std::string name)
{
	std::ranges::transform(name, name.begin(), toupper);
	Utility::replace_all(name, "-", "_");
	if (name == "HARP") return HARP;
	else if (name == "DOUBLE_BASS") return DOUBLE_BASS;
	else if (name == "BASS_DRUM") return BASS_DRUM;
	else if (name == "SNARE") return SNARE;
	else if (name == "CLICK") return CLICK;
	else if (name == "GUITAR") return GUITAR;
	else if (name == "FLUTE") return FLUTE;
	else if (name == "BELL") return BELL;
	else if (name == "CHIME") return CHIME;
	else if (name == "XYLOPHONE") return XYLOPHONE;
	else if (name == "IRON_XYLOPHONE") return IRON_XYLOPHONE;
	else if (name == "COW_BELL") return COW_BELL;
	else if (name == "DIDGERIDOO") return DIDGERIDOO;
	else if (name == "BIT") return BIT;
	else if (name == "BANJO") return BANJO;
	else if (name == "PLING") return PLING;
	else if (name == "TRUMPET") return TRUMPET;
	else if (name == "EXPOSED_TRUMPET") return EXPOSED_TRUMPET;
	else if (name == "WEATHERED_TRUMPET") return WEATHERED_TRUMPET;
	else if (name == "OXIDIZED_TRUMPET") return OXIDIZED_TRUMPET;
	else if (name == "CUSTOM") return CUSTOM;
	else throw std::invalid_argument("The inputted instrument does not correspond to a valid Minecraft note block instrument");
}

bool Instrument::operator==(const Instrument instrument) const
{
	return instrument_type == instrument.instrument_type;
}
