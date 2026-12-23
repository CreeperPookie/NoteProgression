#include "Error.h"

#include <algorithm>
#include <iostream>
#include <stdexcept>

using std::cerr;
using std::cout;
using std::endl;

int Error::get_error_code() const
{
    return error;
}

std::string Error::get_error_message() const
{
	switch (error)
	{
		case SUCCESS: return "";
		case MISSING_DELAY: return "The provided completion delay argument wasn't specified!";
		case INVALID_DELAY: return "The provided completion delay argument is not a valid number!";
		case DELAY_OUT_OF_RANGE: return "The provided completion delay argument is out of range!";
		case MISSING_START_NOTE: return "The provided start note argument wasn't specified!";
		case INVALID_START_NOTE: return "The provided start note argument is not a valid musical note!";
		case MISSING_END_NOTE: return "The provided end note argument wasn't specified!";
		case INVALID_END_NOTE: return "The provided end note argument is not a valid musical note!";
		case MISSING_LENGTH: return "The provided length argument wasn't specified!";
		case INVALID_LENGTH: return "The provided length argument is not a valid number!";
		case LENGTH_TOO_LOW: return "The provided length argument cannot be less than 1!";
		case MISSING_NBS_VERSION: return "The provided NBS version argument wasn't specified!";
		case INVALID_NBS_VERSION: return "The provided NBS version argument is not a valid number!";
		case INVALID_NBS_VERSION_INSTRUMENT: return "The provided instrument does not exist in the specified NBS version!";
		case NBS_VERSION_NOT_SUPPORTED: return "The provided NBS version is not supported; only versions up to 6 are supported!";
		case MISSING_VIBRATO: return "The provided vibrato argument wasn't specified!";
		case INVALID_VIBRATO: return "The provided vibrato argument is not a valid vibrato value!";
		case MISSING_VIBRATO_START_MODE: return "The provided vibrato start mode argument wasn't specified!";
		case INVALID_VIBRATO_START_MODE: return "The provided vibrato start mode argument is not valid!";
		case MISSING_VIBRATO_DIRECTION: return "The provided vibrato direction argument wasn't specified!";
		case INVALID_VIBRATO_DIRECTION: return "The provided vibrato direction argument isn't valid!";
		case MISSING_VIBRATO_START_DIRECTION: return "The provided vibrato start direction argument wasn't specified!";
		case INVALID_VIBRATO_START_DIRECTION: return "The provided vibrato start direction argument isn't valid!";
		case MISSING_VIBRATO_DISTANCE: return "The provided vibrato distance argument wasn't specified!";
		case INVALID_VIBRATO_DISTANCE: return "The provided vibrato distance argument isn't valid!";
		case VIBRATO_DISTANCE_TOO_LOW: return "The provided vibrato distance argument is too low!";
		case MISSING_NOTE_MODE: return "The provided note mode argument wasn't specified!";
		case INVALID_NOTE_MODE: return "The provided note mode argument is not a valid note mode!";
		case NOTE_MODE_NOT_QUADRATIC: return "The provided note mode is not quadratic!";
		case MISSING_FADE_START: return "The provided fade start argument wasn't specified!";
		case INVALID_FADE_START: return "The provided fade start argument is not a valid number!";
		case FADE_START_OUT_OF_RANGE: return "The provided fade start argument is out of range!";
		case MISSING_FADE_END: return "The provided fade end argument wasn't specified!";
		case INVALID_FADE_END: return "The provided fade end argument is not a valid number!";
		case FADE_END_OUT_OF_RANGE: return "The provided fade end argument is out of range!";
		case MISSING_FADE_MODE: return "The provided fade mode argument wasn't specified!";
		case INVALID_FADE_MODE: return "The provided fade mode argument is not a valid fade mode!";
		case FADE_MODE_NOT_QUADRATIC: return "The provided fade mode is not quadratic!";
		case MISSING_INSTRUMENT: return "The provided instrument argument wasn't specified!";
		case INVALID_INSTRUMENT: return "The provided instrument argument is not a valid Minecraft note block instrument!";
		case MISSING_CUSTOM_INSTRUMENT: return "The provided custom instrument index wasn't specified!";
		case INVALID_CUSTOM_INSTRUMENT: return "The provided custom instrument index is not a valid index!";
		case CUSTOM_INSTRUMENT_OUT_OF_RANGE: return "The provided custom instrument index is out of range; only 256 instruments are allowed, including vanilla instruments!";
		case CUSTOM_INSTRUMENT_INDEX_REQUIRED: return "The provided note mode is custom, but no custom instrument index was specified!";
		case MISSING_PANNING_MODE: return "The provided panning mode argument wasn't specified!";
		case INVALID_PANNING_MODE: return "The provided panning mode argument is not a valid panning mode!";
		case MISSING_NBS_EXPORT: return "The provided arguments require NBS export to be enabled!";
		case MISSING_FADE_RANGE: return "The provided fade range argument wasn't specified!";
		case INVALID_NOTES: return "The provided notes are not valid musical notes!";
		case SAME_NOTES: return "The provided start and end notes are the same!";
		case MISSING_RANDOM: return "The note mode must be set to random for those arguments!";
		case MISSING_RANDOM_PATTERN: return "The provided random pattern argument was not specified!";
		case INVALID_RANDOM_PATTERN: return "The provided random pattern argument is not a valid note pattern!";
		case MISSING_RANDOM_PERIOD: return "The provided random period argument was not specified!";
		case INVALID_RANDOM_PERIOD: return "The provided random period argument is not a valid number!";
		case RANDOM_PERIOD_TOO_LOW: return "The provided random period argument must be at least 1!";
		case RANDOM_PERIOD_TOO_HIGH: return "The provided random period argument cannot be higher than the total length!";
		default: return "Unknown error!";
	}
}

Error Error::get_error_by_name(std::string name)
{
    std::ranges::transform(name, name.begin(), toupper);
	if (name == "SUCCESS") return SUCCESS;
	else if (name == "MISSING_DELAY") return MISSING_DELAY;
	else if (name == "INVALID_DELAY") return INVALID_DELAY;
	else if (name == "DELAY_OUT_OF_RANGE") return DELAY_OUT_OF_RANGE;
	else if (name == "MISSING_START_NOTE") return MISSING_START_NOTE;
	else if (name == "INVALID_START_NOTE") return INVALID_START_NOTE;
	else if (name == "MISSING_END_NOTE") return MISSING_END_NOTE;
	else if (name == "INVALID_END_NOTE") return INVALID_END_NOTE;
	else if (name == "MISSING_LENGTH") return MISSING_LENGTH;
	else if (name == "INVALID_LENGTH") return INVALID_LENGTH;
	else if (name == "LENGTH_TOO_LOW") return LENGTH_TOO_LOW;
	else if (name == "MISSING_NBS_VERSION") return MISSING_NBS_VERSION;
	else if (name == "INVALID_NBS_VERSION") return INVALID_NBS_VERSION;
	else if (name == "INVALID_NBS_VERSION_INSTRUMENT") return INVALID_NBS_VERSION_INSTRUMENT;
	else if (name == "NBS_VERSION_NOT_SUPPORTED") return NBS_VERSION_NOT_SUPPORTED;
	else if (name == "MISSING_VIBRATO") return MISSING_VIBRATO;
	else if (name == "INVALID_VIBRATO") return INVALID_VIBRATO;
	else if (name == "MISSING_VIBRATO_START_MODE") return MISSING_VIBRATO_START_MODE;
	else if (name == "INVALID_VIBRATO_START_MODE") return INVALID_VIBRATO_START_MODE;
	else if (name == "MISSING_VIBRATO_DIRECTION") return MISSING_VIBRATO_DIRECTION;
	else if (name == "INVALID_VIBRATO_DIRECTION") return INVALID_VIBRATO_DIRECTION;
	else if (name == "MISSING_VIBRATO_START_DIRECTION") return MISSING_VIBRATO_START_DIRECTION;
	else if (name == "INVALID_VIBRATO_START_DIRECTION") return INVALID_VIBRATO_START_DIRECTION;
	else if (name == "MISSING_VIBRATO_DISTANCE") return MISSING_VIBRATO_DISTANCE;
	else if (name == "INVALID_VIBRATO_DISTANCE") return INVALID_VIBRATO_DISTANCE;
	else if (name == "VIBRATO_DISTANCE_TOO_LOW") return VIBRATO_DISTANCE_TOO_LOW;
	else if (name == "MISSING_NOTE_MODE") return MISSING_NOTE_MODE;
	else if (name == "INVALID_NOTE_MODE") return INVALID_NOTE_MODE;
	else if (name == "NOTE_MODE_NOT_QUADRATIC") return NOTE_MODE_NOT_QUADRATIC;
	else if (name == "MISSING_FADE_START") return MISSING_FADE_START;
	else if (name == "INVALID_FADE_START") return INVALID_FADE_START;
	else if (name == "FADE_START_OUT_OF_RANGE") return FADE_START_OUT_OF_RANGE;
	else if (name == "MISSING_FADE_END") return MISSING_FADE_END;
	else if (name == "INVALID_FADE_END") return INVALID_FADE_END;
	else if (name == "FADE_END_OUT_OF_RANGE") return FADE_END_OUT_OF_RANGE;
	else if (name == "MISSING_FADE_MODE") return MISSING_FADE_MODE;
	else if (name == "INVALID_FADE_MODE") return INVALID_FADE_MODE;
	else if (name == "FADE_MODE_NOT_QUADRATIC") return FADE_MODE_NOT_QUADRATIC;
	else if (name == "MISSING_INSTRUMENT") return MISSING_INSTRUMENT;
	else if (name == "INVALID_INSTRUMENT") return INVALID_INSTRUMENT;
	else if (name == "MISSING_CUSTOM_INSTRUMENT") return MISSING_CUSTOM_INSTRUMENT;
	else if (name == "INVALID_CUSTOM_INSTRUMENT") return INVALID_CUSTOM_INSTRUMENT;
	else if (name == "CUSTOM_INSTRUMENT_OUT_OF_RANGE") return CUSTOM_INSTRUMENT_OUT_OF_RANGE;
	else if (name == "CUSTOM_INSTRUMENT_REQUIRED") return CUSTOM_INSTRUMENT_INDEX_REQUIRED;
	else if (name == "MISSING_PANNING_MODE") return MISSING_PANNING_MODE;
	else if (name == "INVALID_PANNING_MODE") return INVALID_PANNING_MODE;
	else if (name == "MISSING_NBS_EXPORT") return MISSING_NBS_EXPORT;
	else if (name == "MISSING_FADE_RANGE") return MISSING_FADE_RANGE;
	else if (name == "INVALID_NOTES") return INVALID_NOTES;
	else if (name == "NOTES_SAME") return SAME_NOTES;
	else if (name == "MISSING_RANDOM") return MISSING_RANDOM;
	else if (name == "MISSING_RANDOM_PATTERN") return MISSING_RANDOM_PATTERN;
	else if (name == "INVALID_RANDOM_PATTERN") return INVALID_RANDOM_PATTERN;
	else throw std::invalid_argument("The inputted Error type " + name + " does not correspond to a valid Error");
}

int Error::print_error(const Error error, const std::string& extra)
{
	return print_error(error, std::initializer_list<std::string_view>{extra});
}

int Error::print_error(const Error error, const std::initializer_list<std::string_view> extra = {})
{
	if (error == SUCCESS) return 0;
	cerr << "Invalid arguments!" << endl;
	cerr << error.get_error_message() << endl;
	for (const auto& extra_error : extra) cerr << extra_error << endl;
	return error.get_error_code();
}

int Error::print_error(const ErrorType error_type)
{
	return print_error(Error(error_type));
}

bool Error::operator==(const Error other_error) const
{
	return error == other_error.error;
}

bool Error::operator==(const ErrorType other_error_type) const
{
	return error == other_error_type;
}
