#include "NoteProgression.h"

#include <cstring>
#include <windows.h>

#include "Utility.h"
#include "enums/Direction.h"
#include "note/random/RandomPattern.h"
#include "util/NBSFile.h"
#include "util/error/Error.h"

#include "note/Note.h"
#include "note/enums/GenerationMode.h"
#include "note/enums/Panning.h"
#include "util/Constants.h"

int main(const int argc, const char* argv[])
{
	auto note_progression = NoteProgression();
	if (const int parse_result = note_progression.parse_arguments(argc, argv); parse_result != 0)
	{
		if (parse_result > 0) return parse_result;
		else return 0; // negative codes shouldn't make a progression, such as printing help or version
	}
	if (const int validation_result = note_progression.validate_data(); validation_result != 0) return validation_result;
	note_progression.main();
	return 0;
}

bool NoteProgression::is_argument(const string& argument, const string& base_value)
{
	return is_argument(argument, std::initializer_list<std::string_view>{base_value});
}

bool NoteProgression::is_argument(string argument, const std::initializer_list<std::string_view> base_values)
{
	std::string_view prefixes[] = { "-", "--", "/" };
	Utility::replace_all(argument, "_", "-");
	int prefix_index = -1;
	for (const auto& prefix : prefixes)
	{
		if (argument.starts_with(prefix)) prefix_index++;
	}
	if (constexpr std::size_t length = std::size(prefixes); prefix_index < 0 || prefix_index >= static_cast<int>(length)) return false;
	argument = argument.substr(prefixes[prefix_index].size());
	for (auto base_value_sv : base_values)
	{
		std::string base_value(base_value_sv);
		Utility::replace_all(base_value, "_", "-");
		if (argument == base_value) return true;
	}
	return false;
}

template <std::size_t N>
bool NoteProgression::is_argument(string argument, const char* const (&base_values)[N])
{
	std::string_view prefixes[] = { "-", "--", "/" };
	int prefix_index = -1;
	for (const auto& prefix : prefixes)
	{
		if (argument.starts_with(prefix)) prefix_index++;
	}
	if (constexpr std::size_t length = std::size(prefixes); prefix_index < 0 || prefix_index >= static_cast<int>(length)) return false;
	argument = argument.substr(prefixes[prefix_index].size());
	Utility::replace_all(argument, "_", "-");
	for (std::size_t i = 0; i < N; ++i)
	{
		std::string base_value = base_values[i];
		Utility::replace_all(base_value, "_", "-");
		if (argument == base_value) return true;
	}
	return false;
}

void NoteProgression::print_help()
{
	// Base output
	cout << "Notes are standard musical notes followed by a number for their respective octave (i.e. F#4) with an optionally specified cent value preceding it (i.e: C4+32c)" << endl;
	cout << "Usage:" << endl;
	cout << "-no-delay: disables the 5 second delay on completion; useful for scripting!" << endl;
	cout << "-delay: sets the completion delay, in ms;" << endl;
	cout << "\ta delay of 0 has the same effect as --no-delay" << endl;
	cout << "-debug: enables debug output, which outputs additional information about the generated progression" << endl;
	cout << "-no-info: disables outputting any printed text other than the generated progression (unless exporting as NBS, in which case this will output nothing)" << endl;
	cout << "\tand errors to the console; useful for parsing output with a script" << endl;
	cout << "-start: the first note to start the progression from (required)" << endl;
	cout << "-end: the last note to end the progression to (required)" << endl;
	cout << "-length: the length of the progression notes (required)" << endl;
	cout << "-include-base-note: includes the first note in the generated progression;" << endl;
	cout << "\tthis will also cause the progression to generate one less note (as the inputted first note will become the outputted first note)" << endl;
	cout << "-include-end-note: includes the last note in the generated progression;" << endl;
	cout << "\tlike with -include-base-note, this will also cause the progression to generate one less note (as the inputted last note will become the outputted last note)" << endl;
	cout << "\t-include-base-note and -include-end-note can be used together!" << endl << endl;
	cout << "-note-mode: allows you to change the note generation mode;" << endl;
	cout << "\tlinear: a generation type that changes the note key consistently over time; for example, for a full C scale: C, C#, D, D#, E, ..." << endl;
	cout << "\tquadratic: a generation type that changes the note key increasingly over time; for example, for the same scale: C, E-3c, F#-35c, G4+14, ... C-40c, C-10c, C+1" << endl;
	cout << "\t\tthis causes the per-note jumps start off extremely rapid, but significantly slow down toward the end;" << endl;
	cout << "\t\t-flip-note-quadratic-functions: reverses the functions used for quadratic note generation, effectively flipping the order of the generation;" << endl;
	cout << "\t\tthis can be useful for making the outputted note progression have a different feel, such as *starting* with a large drop-off instead of slowly changing to it" << endl << endl;
	cout << "\trandom: a generation type that generates notes randomly between the start and end note;" << endl;
	cout << "\trandom-linear: similar to random, except instead of generating entirely random notes," << endl;
	cout << "\t\tit generates random segments that linearly transition between two randomly generated notes;" << endl;
	cout << "\trandom-quadratic: similar to random-linear, except instead of generating a linear transition, this will generate a quadratic segments instead;" << endl;
	cout << "\t\tthese can help smooth the randomness and feel more natural" << endl;
	cout << "\tstatic: a generation type that outputs the same note repeatedly for the entire length of the progression" << endl;
	cout << "\tuseful if you the instrument only needs a fade or is percussion!" << endl;

	// Random options
	cout << "Random note generation options:" << endl;
	cout << "\t-random-segment-period: if generating notes randomly with random-linear or random-quadratic modes, this specifies the maximum length of each random segment;" << endl;
	cout << "\t\tif specified, the segment length will be constant to what you set (unless the last segment is longer than the target length, in which case it will be clamped appropriately)" << endl;
	cout << "\t\totherwise, this will be randomly chosen *for each segment* between 4 and 10, again not exceeding the total provided length;" << endl;
	cout << "\t\tthis value cannot be greater than the total length of the progression minus any included base/end notes!" << endl;
	cout << "-random-pitch: if generating notes randomly, this will give the random notes a random pitch within [-49, 50] cents" << endl;

	// Vibrato options
	cout << "Vibrato options:" << endl;
	cout << "-vibrato: specifies the amount of vibrato range (in cents or semitones, as a decimal) from 0 to apply to all notes after generation;" << endl;
	cout << "\tby default, this is applied through both its positive and negative, so a vibrato of 40 cents will range from 40 to -40" << endl;
	cout << "-vibrato-start-note_mode: specifies what the start of the vibrato cycle should be," << endl;
	cout << "\tpositive: specifies the start of the vibrato cycle should start on the high range of the vibrato range;" << endl;
	cout << "\tnegative: specifies the start of the vibrato cycle should start on the low range of the vibrato range;" << endl;
	cout << "\tnormal: specifies the start of the vibrato cycle should start on the natural note of the progression, with no shift;" << endl;
	cout << "\t\tas vibrato alternates notes between lower, normal, and higher (depending on its range), this determines which one should be picked for the first note" << endl;
	cout << "-vibrato-direction: specifies which way the vibrato should be processed over the notes;" << endl;
	cout << "\tbidirectional: default, indicates vibrato should cycle from lower, normal, higher, and lower;" << endl;
	cout << "\tpositive: indicates vibrato should cycle from normal, higher, and normal only," << endl;
	cout << "\t\tthis will likely give the overall progression a higher pitched feel (as half of the notes will be pitched only up)" << endl;
	cout << "\tnegative: indicates vibrato should cycle from normal, lower, and lower only," << endl;
	cout << "\t\tsimilarly to positive, this will likely give the progression a lower pitched feel for the same reason" << endl;
	cout << "-vibrato-fade-distance: specifies the distance (in number of notes) over which the vibrato effect should fade in;" << endl;
	cout << "\tfor example, if set to 4, every 4 notes will gradually fade to the target vibrato effect, cycling back down when it gets to the end;" << endl;
	cout << "\tif there aren't enough notes left for the fade, it will fall back to however many are left" << endl << endl;

	// NBS
	cout << "NBS options:" << endl;
	cout << "-nbs: enables exporting as a Note Block Studio song (.nbs) instead of as text;" << endl;
	cout << "\t-nbs also enables other arguments for exporting:" << endl;
	cout << "-instrument: specifies the instrument to use for the notes;" << endl;
	cout << "\tMust be a valid note block instrument, such as pling or harp;" << endl;
	cout << "\tthis can also be \"custom\" for a custom instrument too; however, you may want to consider setting the next argument:" << endl;
	cout << "-custom-instrument-index: if using a custom instrument, this specifies the index of the custom instrument to output as;" << endl;
	cout << "\tif using the first custom instrument, this is actually implicit and automatically set;" << endl;
	cout << "\tkeep in mind that the first custom instrument starts at index 0!" << endl;

	// Velocity fading
	cout << "Fade options:" << endl;
	cout << "-fade-start: specifies the minimum velocity the fade should start from; cannot be lower than 1 or greater than 100!" << endl;
	cout << "-fade-end: specifies the maximum velocity the fade should end on; cannot be less than one, less than the fade start percent, or greater than 100!" << endl;
	cout << "If outputting with a fade, *both* -fade-start and -fade-end must be specified!" << endl;
	cout << "-fade-mode: specifies the type of fade to output as; this works in the same way as for the note generation mode, but for note velocity:" << endl;
	cout << "\tlinear: a type of fade that changes the velocity consistently; for example for 4 notes: 25%, 50%, 75%, 100%" << endl;
	cout << "\tquadratic: a type of fade that changes the velocity increasingly over time; for example for 4 notes: 12%, 25%, 50%, 100%" << endl;
	cout << "\t\tcan be more effective for rapid build ups!" << endl;
	cout << "\t\t-flip_fade_quadratic_functions: reverses the functions used for quadratic fade generation;" << endl;
	cout << "\t\tthis has exactly the same effect as -flip_note_quadratic_functions, except for velocity generation instead" << endl;

	// Panning
	cout << "Panning options:" << endl;
	cout << "-panning: specifies the type of panning to output as;" << endl;
	cout << "\tleft_to_right: pans all the notes from the left channel to the right" << endl;
	cout << "\tright_to_left: pans all the notes from the right channel to the left" << endl;
	cout << "\tstereo: alternates notes from the left channel and the right, creating a stereo effect when played" << endl;
}

void NoteProgression::print_output(const std::vector<Note>& notes)
{
	if (!this->config.get_output_config().is_no_output()) cout << "Requested transition: " << endl;
	for (int i = 0; i < notes.size(); i++)
	{
		cout << notes[i].to_string();
		if (i < notes.size() - 1) cout << "; ";
	}
	cout << endl;
}

int NoteProgression::parse_arguments(const int argument_count, const char** arguments)
{
	auto& note_config = this->config.get_note_config();
	auto& vibrato_config = this->config.get_vibrato_config();
	auto& nbs_config = this->config.get_nbs_config();
	auto& random_config = this->config.get_random_config();
	auto& output_config = this->config.get_output_config();
	for (int index = 1; index < argument_count; index++)
	{
		if (string argument = arguments[index]; is_argument(argument, "version"))
		{
			cout << "Note Progression v" << std::to_string(NOTE_PROGRESSION_VERSION) << endl;
			return -2;
		}
		else if (is_argument(argument, {"no-delay", "no-cooldown"}))
		{
			if (this->config.is_delay_set() && this->config.get_delay() > 0) return Error::print_error(Error::INVALID_DELAY, "The completion delay cannot be set if the delay is disabled with " + argument + "!");
			else this->config.set_delay(0);
		}
		else if (is_argument(argument, {"delay", "custom-delay"}))
		{
			if (this->config.get_delay() == 0) return Error::print_error(Error::INVALID_DELAY, "The completion delay cannot be set as it was already disabled!");
			else if (argument_count == index + 1) return Error::print_error(Error::MISSING_DELAY);
			const char* delay_argument = arguments[++index];
			size_t converted_chars;
			this->config.set_delay(std::stol(string(delay_argument), &converted_chars));
			if (converted_chars != strlen(delay_argument)) return Error::print_error(Error::INVALID_DELAY);
			else if (this->config.get_delay() < 0) return Error::print_error(Error::DELAY_OUT_OF_RANGE);
		}
		else if (is_argument(argument, "debug")) output_config.set_debug(true);
		else if (is_argument(argument, {"no-info", "no-log-info", "no-output-info"})) output_config.set_no_output(true);
		else if (is_argument(argument, "help"))
		{
			print_help();
			return -1;
		}
		else if (is_argument(argument, {"start", "start-note", "first-note"}))
		{
			if (argument_count == index + 1) return Error::print_error(Error::MISSING_START_NOTE);
			try
			{
				note_config.set_start(Note(arguments[++index]));
			}
			catch (std::invalid_argument &e)
			{
				return Error::print_error(Error::INVALID_NOTES);
			}
		}
		else if (is_argument(argument, {"end", "end-note", "last-note"}))
		{
			if (argument_count == index + 1) return Error::print_error(Error::MISSING_END_NOTE);
			try
			{
				note_config.set_end(Note(arguments[++index]));
			}
			catch (std::invalid_argument &e)
			{
				return Error::print_error(Error::INVALID_NOTES);
			}
		}
		else if (is_argument(argument, {"length", "count"}))
		{
			if (argument_count == index + 1) return Error::print_error(Error::MISSING_LENGTH);
			const char* length_argument = arguments[++index];
			size_t converted_chars;
			try
			{
				note_config.set_length(std::stoi(length_argument, &converted_chars));
			}
			catch (std::invalid_argument &e)
			{
				return Error::print_error(Error::INVALID_LENGTH);
			}
			if (converted_chars != strlen(length_argument)) return Error::print_error(Error::INVALID_LENGTH);
			else if (note_config.get_length() < 1) return Error::print_error(Error::LENGTH_TOO_LOW);
		}
		else if (is_argument(argument, {"note-version", "nbs-version"}))
		{
			if (argument_count == index + 1) return Error::print_error(Error::MISSING_NBS_VERSION);
			const char* nbs_version_argument = arguments[++index];
			size_t converted_chars;
			try
			{
				nbs_config.set_nbs_version(static_cast<byte>(std::stoi(nbs_version_argument, &converted_chars)));
			}
			catch (std::invalid_argument &e)
			{
				return Error::print_error(Error::INVALID_NBS_VERSION);
			}
			if (converted_chars != strlen(nbs_version_argument)) return Error::print_error(Error::INVALID_NBS_VERSION);
			else if (nbs_config.get_nbs_version() < LOWEST_SUPPORTED_NBS_VERSION || nbs_config.get_nbs_version() > HIGHEST_SUPPORTED_NBS_VERSION) return Error::print_error(Error::NBS_VERSION_NOT_SUPPORTED);
		}
		else if (is_argument(argument, {"vibrato", "vibrato-offset"}))
		{
			if (argument_count == index + 1) return Error::print_error(Error::MISSING_VIBRATO);
			if (const char* vibrato_argument = arguments[++index]; string(vibrato_argument) == "random")
			{
				vibrato_config.set_amount(random_config.get_random().get_random_int(1, 100));
				if (!output_config.is_no_output()) cout << "Vibrato offset set to random value: " << vibrato_config.get_amount() << endl;
			}
			else
			{
				size_t converted_chars_int = -1;
				size_t converted_chars_double = -1;
				try
				{
					vibrato_config.set_amount(std::stoi(vibrato_argument, &converted_chars_int));
				}
				catch (std::invalid_argument &e)
				{
					vibrato_config.set_amount(static_cast<int>(std::round(std::stod(string(vibrato_argument), &converted_chars_double))));
					if (converted_chars_double != strlen(vibrato_argument)) return Error::print_error(Error::INVALID_VIBRATO);
					else vibrato_config.set_amount(static_cast<int>(std::round(vibrato_config.get_amount() * 100)));
				}
				if (converted_chars_int != -1 && converted_chars_int != strlen(vibrato_argument)) return Error::print_error(Error::INVALID_VIBRATO);
				else if (vibrato_config.get_amount() < 0) vibrato_config.set_amount(-vibrato_config.get_amount());
			}
		}
		else if (is_argument(argument, "vibrato-start-note-mode"))
		{
			if (argument_count == index + 1) return Error::print_error(Error::MISSING_VIBRATO_START_MODE);
			const string vibrato_start_mode = arguments[++index];
			try
			{
				vibrato_config.set_start_direction(Direction::get_by_name(vibrato_start_mode));
				if (vibrato_config.get_start_direction() == Direction::BIDIRECTIONAL) throw std::invalid_argument("Vibrato start note_mode cannot be bidirectional");
			}
			catch (std::invalid_argument &e)
			{
				return Error::print_error(Error::INVALID_VIBRATO_START_MODE);
			}
		}
		else if (is_argument(argument, "vibrato-direction"))
		{
			if (argument_count == index + 1) return Error::print_error(Error::MISSING_VIBRATO_DIRECTION);
			const string vibrato_direction_argument = arguments[++index];
			try
			{
				vibrato_config.set_direction(Direction::get_by_name(vibrato_direction_argument));
			}
			catch (std::invalid_argument &e)
			{
				return Error::print_error(Error::INVALID_VIBRATO_DIRECTION);
			}
		}
		else if (is_argument(argument, "vibrato-start-direction"))
		{
			if (argument_count == index + 1) return Error::print_error(Error::MISSING_VIBRATO_START_DIRECTION);
			const string vibrato_direction_argument = arguments[++index];
			try
			{
				vibrato_config.set_start_direction(Direction::get_by_name(vibrato_direction_argument));
				if (vibrato_config.get_start_direction() == Direction::BIDIRECTIONAL) throw std::invalid_argument("Vibrato start direction can't be bidirectional");
			}
			catch (std::invalid_argument &e)
			{
				return Error::print_error(Error::INVALID_VIBRATO_START_DIRECTION);
			}
		}
		else if (is_argument(argument, {"vibrato-fade", "vibrato-distance", "vibrato-fade-distance"}))
		{
			if (argument_count == index + 1) return Error::print_error(Error::MISSING_VIBRATO_DISTANCE);
			const char* vibrato_distance_argument = arguments[++index];
			size_t converted_chars;
			try
			{
				vibrato_config.set_fade_distance(std::stoi(vibrato_distance_argument, &converted_chars));
			}
			catch (std::invalid_argument &e)
			{
				return Error::print_error(Error::INVALID_VIBRATO_DISTANCE);
			}
			if (converted_chars != strlen(vibrato_distance_argument)) return Error::print_error(Error::INVALID_VIBRATO_DISTANCE);
			else if (vibrato_config.get_fade_distance() < 1) return Error::print_error(Error::VIBRATO_DISTANCE_TOO_LOW);
		}
		else if (is_argument(argument, "random-pitch")) random_config.set_enabled(true); // is_enabled
		else if (is_argument(argument, {"only-major", "random-only-major"})) random_config.set_pattern(RandomPattern("C,D,E,F,G,A,B"));
		else if (is_argument(argument, {"only-minor", "random-only-minor"})) random_config.set_pattern(RandomPattern("C#,D#,F#,G#,A#"));
		else if (is_argument(argument, {"random-pattern", "random-note-pattern"}))
		{
			if (argument_count == index + 1) return Error::print_error(Error::MISSING_RANDOM_PATTERN);
			try
			{
				random_config.set_pattern(RandomPattern(arguments[++index]));
			}
			catch (std::invalid_argument &e)
			{
				return Error::print_error(Error::INVALID_RANDOM_PATTERN);
			}
		}
		else if (is_argument(argument, {"random-period", "random-note-period", "random-segment-period", "random-note-segment-length", "random-note-segment-period"}))
		{
			if (argument_count == index + 1) return Error::print_error(Error::MISSING_RANDOM_PERIOD);
			const char* random_segment_period_argument = arguments[++index];
			size_t converted_chars;
			try
			{
				random_config.set_segment_length(std::stoi(random_segment_period_argument, &converted_chars));
			}
			catch (std::invalid_argument &e)
			{
				return Error::print_error(Error::INVALID_RANDOM_PERIOD);
			}
			if (converted_chars != strlen(random_segment_period_argument)) return Error::print_error(Error::INVALID_RANDOM_PERIOD);
			else if (random_config.get_segment_length() < 1) return Error::print_error(Error::RANDOM_PERIOD_TOO_LOW);
			else if (random_config.get_segment_length() > note_config.get_length()) return Error::print_error(Error::RANDOM_PERIOD_TOO_HIGH);
		}
		else if (is_argument(argument, {"note_mode", "note-note_mode"}))
		{
			if (argument_count == index + 1) return Error::print_error(Error::MISSING_NOTE_MODE);
			const string note_mode_argument = arguments[++index];
			try
			{
				note_config.set_note_mode(GenerationMode::get_generation_mode(note_mode_argument));
			}
			catch (std::invalid_argument &e)
			{
				return Error::print_error(Error::INVALID_NOTE_MODE);
			}
		}
		else if (is_argument(argument, "fade-start"))
		{
			if (argument_count == index + 1) return Error::print_error(Error::MISSING_FADE_START);
			const char* fade_start_argument = arguments[++index];
			try
			{
				note_config.set_fade_start(Utility::string_to_int(fade_start_argument));
			}
			catch (std::invalid_argument& e)
			{
				return Error::print_error(Error::INVALID_FADE_START);
			}
			if (note_config.get_fade_start() < 1 || note_config.get_fade_start() > 100) return Error::print_error(Error::FADE_START_OUT_OF_RANGE);
		}
		else if (is_argument(argument, "fade-end"))
		{
			if (argument_count == index + 1) return Error::print_error(Error::MISSING_FADE_END);
			const char* fade_end_argument = arguments[++index];
			try
			{
				note_config.set_fade_end(Utility::string_to_int(fade_end_argument));
			}
			catch (std::invalid_argument& e)
			{
				return Error::print_error(Error::INVALID_FADE_END);
			}
			if (note_config.get_fade_end() < 1 || note_config.get_fade_end() > 100) return Error::print_error(Error::FADE_END_OUT_OF_RANGE);
		}
		else if (is_argument(argument, {"fade-mode", "fade-note-mode"}))
		{
			if (argument_count == index + 1) return Error::print_error(Error::MISSING_FADE_MODE);
			const string fade_mode_argument = arguments[++index];
			try
			{
				note_config.set_fade_mode(GenerationMode::get_generation_mode(fade_mode_argument));
			}
			catch (std::invalid_argument &e)
			{
				return Error::print_error(Error::INVALID_FADE_MODE);
			}
		}
		else if (is_argument(argument, "instrument"))
		{
			if (argument_count == index + 1) return Error::print_error(Error::MISSING_INSTRUMENT);
			const string instrument_argument = arguments[++index];
			try
			{
				note_config.set_instrument(Instrument::get_instrument(instrument_argument));
				if (note_config.get_instrument() == Instrument::CUSTOM && nbs_config.get_custom_instrument_index() == -1) nbs_config.set_custom_instrument_index(0);
			}
			catch (std::invalid_argument &e)
			{
				return Error::print_error(Error::INVALID_INSTRUMENT);
			}
		}
		else if (is_argument(argument, "custom-instrument-index"))
		{
			if (argument_count == index + 1) return Error::print_error(Error::MISSING_CUSTOM_INSTRUMENT);
		    string instrument_index_string = arguments[++index];
		    try
		    {
		    	nbs_config.set_custom_instrument_index(Utility::string_to_int(instrument_index_string));
		    }
		    catch (std::invalid_argument& e)
		    {
		    	return Error::print_error(Error::INVALID_CUSTOM_INSTRUMENT);
		    }
		}
		else if (is_argument(argument, "panning"))
		{
			if (argument_count == index + 1) return Error::print_error(Error::MISSING_PANNING_MODE);
			const string panning_argument = arguments[++index];
			try
			{
				note_config.set_panning_mode(Panning::get_panning_type_by_name(panning_argument));
			}
			catch (std::invalid_argument &e)
			{
				return Error::print_error(Error::INVALID_PANNING_MODE);
			}
		}
		else if (is_argument(argument, { "flip-note-quadratic-functions", "reverse-note-quadratic-functions" }))
		{
			note_config.set_note_quadratics_flipped(true);
			if (note_config.get_note_mode() != GenerationMode::QUADRATIC)
			{
				if (!output_config.is_no_output()) cout << "Quadratic note mode will be enabled as it's required for flipping functions!" << endl;
				note_config.set_note_mode(GenerationMode::QUADRATIC);
			}
		}
		else if (is_argument(argument, { "flip-fade-quadratic-functions", "reverse-fade-quadratic-functions" }))
		{
			note_config.set_fade_quadratics_flipped(true);
			if (note_config.get_fade_mode() != GenerationMode::QUADRATIC)
			{
				if (!output_config.is_no_output()) cout << "Quadratic fade mode will be enabled as it's required for flipping functions!" << endl;
				note_config.set_fade_mode(GenerationMode::QUADRATIC);
			}
		}
		else if (is_argument(argument, "nbs")) nbs_config.set_nbs_version(HIGHEST_SUPPORTED_NBS_VERSION); // is_enabled
		else if (is_argument(argument, { "include-start-note", "include-base-note", "add-start-note" })) note_config.set_includes_start_note(true); // includes_start_note
		else if (is_argument(argument, { "include-end-note", "add-end-note" })) note_config.set_includes_end_note(true); // includes_end_note
		else if (!output_config.is_no_output()) cout << "Warning: Unknown argument " << argument << endl;
	}
	return 0;
}

int NoteProgression::validate_data()
{
	auto& note_config = this->config.get_note_config();
	const auto& output_config = this->config.get_output_config();
	if (note_config.get_start().is_valid()) note_config.get_start().set_instrument(note_config.get_instrument());
	if (note_config.get_end().is_valid()) note_config.get_end().set_instrument(note_config.get_instrument());
	if (note_config.get_note_mode().is_random() && !note_config.get_start().is_valid())
	{
		note_config.set_start(Note("A0"));
		note_config.get_start().set_instrument(note_config.get_instrument());
	}
	if (note_config.get_note_mode().is_random() && !note_config.get_end().is_valid())
	{
		note_config.set_end(Note("C8"));
		note_config.get_end().set_instrument(note_config.get_instrument());
	}
	else if (note_config.get_note_mode() == GenerationMode::LINEAR && !note_config.get_end().is_valid() || note_config.get_start() == note_config.get_end())
	{
		note_config.set_note_mode(GenerationMode::STATIC);
		if (!output_config.is_no_output() && output_config.is_debug()) cout << "End note not specified or duplicated, assuming static note generation!" << endl;
	}
	if (note_config.get_length() == -1) return Error::print_error(Error::MISSING_LENGTH);
	int offset = 2;
	if (note_config.includes_start_note()) offset--;
	if (note_config.includes_end_note()) offset--;
	const auto& nbs_config = this->config.get_nbs_config();
	if (note_config.get_length() + (2 - offset) < 2) return Error::print_error(Error::MISSING_LENGTH);
	if (nbs_config.is_enabled())
	{
			if (nbs_config.get_nbs_version() < 4 && note_config.get_panning_mode() != Panning::PAN_NONE && !output_config.is_no_output()) cout << "Warning: Panning note_mode was specified for NBS version " << nbs_config.get_nbs_version() << " that doesn't support note panning!";
        	if (nbs_config.get_nbs_version() < 4 && (note_config.get_fade_start() == -1 || note_config.get_fade_end() == -1) && !output_config.is_no_output()) cout << "Warning: Note fade was specified for NBS version " << nbs_config.get_nbs_version() << " that doesn't support note velocity!";
        	if (note_config.get_instrument() == Instrument::CUSTOM && nbs_config.get_custom_instrument_index() == -1) return Error::print_error(Error::CUSTOM_INSTRUMENT_INDEX_REQUIRED); // with the 0 fallback, this really shouldn't happen
        	else if (nbs_config.is_enabled() && note_config.get_instrument().get_instrument_id() >= Instrument::get_max_instruments(nbs_config.get_nbs_version())) return Error::print_error(Error::INVALID_NBS_VERSION_INSTRUMENT);
        	else if (nbs_config.get_custom_instrument_index() >= Instrument::get_max_custom_instruments(nbs_config.get_nbs_version())) return Error::print_error(Error::CUSTOM_INSTRUMENT_OUT_OF_RANGE, "Maximum instruments: " + std::to_string(Instrument::get_max_instruments(nbs_config.get_nbs_version())) + "(indexes start at 0)");
        	else if ((note_config.get_fade_start() == -1) != (note_config.get_fade_end() == -1)) return Error::print_error(Error::MISSING_FADE_RANGE);// Check if only one fade percentage is specified
	}
	else if ((note_config.get_fade_start() != 100 && note_config.get_fade_end() != 100) || note_config.get_panning_mode() != Panning::PAN_NONE || nbs_config.get_custom_instrument_index() > -1) return Error::print_error(Error::MISSING_NBS_EXPORT);
	if (note_config.get_note_mode() != GenerationMode::QUADRATIC && note_config.is_note_quadratics_flipped()) return Error::print_error(Error::NOTE_MODE_NOT_QUADRATIC);
	if (note_config.get_fade_mode() != GenerationMode::QUADRATIC && note_config.is_fade_quadratics_flipped()) return Error::print_error(Error::FADE_MODE_NOT_QUADRATIC);
	if (!note_config.get_note_mode().is_random() && this->config.get_random_config().is_enabled()) return Error::print_error(Error::MISSING_RANDOM);
	return 0;
}

Note NoteProgression::generate_random_note(Note start, Note end, const Instrument instrument, const bool random_pitch, const RandomPattern& random_pattern)
{
	Note result;
	if (end < start)
	{
		const Note temp = start;
		start = end;
		end = temp;
	}
	auto& random_config = this->config.get_random_config();
	if (!random_pitch && start.equals_ignore_pitch(end) || start == end) result = end;
	else
	{
		do
		{
			result = Note(random_config.get_random().get_random_int(start.get_id(), end.get_id()));
		}
		while (!random_pattern.is_allowed(result));
	}
	result.set_instrument(instrument);
	if (random_pitch) do
	{
		result.set_cents(random_config.get_random().get_random_int(-49, 50));
	}
	while ((result.equals_ignore_pitch(start) && start.get_cents() < 0 ? result.get_cents() < start.get_cents() : result.get_cents() > start.get_cents()) || (result.equals_ignore_pitch(end) && result.get_cents() > 0 && result.get_cents() > end.get_cents()));
	else result.set_cents(static_cast<int>(std::round((start.get_cents() + end.get_cents()) / 2.0)));
	return result;
}

vector<Note> NoteProgression::get_note_progression(const Note& segment_start, const Note& segment_end, const int segment_length, int& offset)
{
	vector<Note> notes;
	Note start_note = segment_start.clone();
	Note end_note = segment_end.clone();
	auto& note_config = this->config.get_note_config();
	auto& random_config = this->config.get_random_config();
	switch (note_config.get_note_mode())
	{
		case GenerationMode::STATIC:
		case GenerationMode::RANDOM_NORMAL:
		{
			for (int i = 0; i < segment_length - offset; i++)
			{
				Note note;
				if (note_config.get_note_mode() == GenerationMode::STATIC) note = segment_start.clone();
				else note = generate_random_note(segment_start, segment_end, segment_start.get_instrument(), random_config.is_enabled(), random_config.get_pattern());
				notes.push_back(note);
			}
			break;
		}
		case GenerationMode::LINEAR:
		case GenerationMode::QUADRATIC:
		case GenerationMode::RANDOM_LINEAR:
		case GenerationMode::RANDOM_QUADRATIC:
		{
			while (notes.size() < segment_length - (note_config.includes_end_note() ? 1 : 0))
			{
				int64_t total_length = note_config.get_note_mode().is_random() ? std::min(static_cast<int64_t>(random_config.get_segment_length()), static_cast<int64_t>(segment_length - notes.size())) : segment_length;
				int64_t random_length = -1;
				if (note_config.get_note_mode().is_random() && total_length < 0) total_length = random_length = random_config.get_random().get_random_int64(4, std::min(10LL, static_cast<int64_t>(segment_length - notes.size())));
				auto& output_config = this->config.get_output_config();
				if (random_length != -1 && !output_config.is_no_output() && output_config.is_debug()) cout << "Generated random segment length of " << random_length << " notes" << endl;
				if (notes.size() + total_length == segment_length - 1) total_length++;
				const bool is_first_segment = notes.empty();
				const bool is_last_segment = notes.size() + total_length == segment_length;
				if (is_first_segment || is_last_segment)
				{
					if (is_first_segment && !note_config.includes_start_note()) total_length++;
					if (is_last_segment && !note_config.includes_end_note()) total_length++;
				}
				if (!is_last_segment && note_config.get_note_mode().is_random()) while (true)
				{
					if (Note random_note = generate_random_note
					(
						segment_start,
						segment_end, segment_start.get_instrument(),
						random_config.is_enabled(),
						random_config.get_pattern()); !
						end_note.equals_ignore_pitch(random_note))
					{
						end_note = random_note;
						break;
					}
				}
				else if (note_config.get_note_mode().is_random()) note_config.set_end(segment_end.clone());
				if (total_length == 2 && total_length == random_length)
				{
					notes.push_back(start_note);
					notes.push_back(end_note);
					note_config.set_start(note_config.get_end());
					continue;
				}
				double current_precision_loss = 0;
				double cent_step_exact = 0;
				const double semitone_difference = start_note.compare(end_note);
				int cent_step = 0;
				if (note_config.get_note_mode() == GenerationMode::LINEAR || note_config.get_note_mode() == GenerationMode::RANDOM_LINEAR)
				{
					cent_step_exact = ((semitone_difference / static_cast<double>(total_length - (note_config.includes_end_note() ? 1 : 0))) * 100.0);
					if (!output_config.is_no_output() && output_config.is_debug()) cout << "exact cent step: " << cent_step_exact << endl;
					cent_step = static_cast<int>(cent_step_exact < 0 ? ceil(cent_step_exact) : floor(cent_step_exact));
				}
				Note current_note = start_note.clone();
				int cent_offset = 0;
				const uint64_t loop_start = !is_first_segment ? 0 : note_config.includes_start_note() ? 0 : 1;
				const uint64_t loop_end = total_length - (!is_last_segment ? 0 : (note_config.includes_end_note() ? 0 : 1));
				for (uint64_t i = loop_start; i < loop_end; i++)
				{
					Note last_note;
					if (note_config.get_note_mode() == GenerationMode::QUADRATIC || note_config.get_note_mode() == GenerationMode::RANDOM_QUADRATIC)
					{
						// https://www.desmos.com/calculator/9jv1asddng
						double target_semitone;
						const double length_square_reciprocal = 1.0 / static_cast<double>(Utility::square(total_length));
						const int note_distance = note_config.get_end().get_id() - start_note.get_id();
						if (note_config.is_note_quadratics_flipped()) target_semitone = (-note_distance * length_square_reciprocal * static_cast<double>(Utility::square(i - total_length)) + note_config.get_end().get_id());
						else target_semitone = (note_distance * length_square_reciprocal * static_cast<double>(Utility::square(i)) + start_note.get_id());
						cent_step_exact = -round((((notes.empty() ? start_note.get_id() : notes[notes.size() - 1].get_id()) * 100) + (notes.empty() ? start_note : notes[notes.size() - 1]).get_cents() - (target_semitone * 100)));
						cent_step = static_cast<int>(cent_step_exact < 0 ? ceil(cent_step_exact) : floor(cent_step_exact));
					}
					last_note = current_note.clone(); // unused for debugger evaluation
					if (i > 0 || !note_config.includes_start_note())
					{
						current_precision_loss += cent_step_exact - cent_step;
						if (current_precision_loss != 0 && abs(current_precision_loss / 0.495) >= 1)
						{
							if (!output_config.is_no_output() && output_config.is_debug()) cout << "new precision loss: " << current_precision_loss << endl;
							cent_offset = static_cast<int>(round(current_precision_loss + 0.051));
							if (!output_config.is_no_output() && output_config.is_debug()) cout << "detected precision loss, adding " << cent_offset << " cents" << endl;
							current_precision_loss -= cent_offset;
						}
						current_note.offset_cents(cent_step + cent_offset);
						cent_offset = 0;
					}
					notes.push_back(current_note.clone());
				}
				if (note_config.get_note_mode().is_random() && !is_last_segment) note_config.set_start(notes.back().clone());
				if (!output_config.is_no_output() && output_config.is_debug() && random_length != -1)
				{
					cout << "Created segment of length " << random_length << ": ";
					for (uint64_t i = notes.size() - random_length; i < notes.size(); i++)
					{
						cout << notes[i].to_string();
						if (i < notes.size() - 1) cout << ", ";
						else cout << endl;
					}
				}
				if ((!note_config.includes_end_note() && !Utility::is_near(notes.back().compare(end_note), cent_step_exact / 100.0, 0.01)) || (note_config.includes_end_note() && notes.back() != note_config.get_end()))
				{
					int total_cent_offset = note_config.get_end().get_cents() - notes.back().get_cents();
					if (!note_config.includes_end_note()) total_cent_offset -= cent_step;
					uint64_t start_point = 0;
					for (int local_cent_offset = 0; local_cent_offset < abs(total_cent_offset); local_cent_offset++)
					{
						start_point = static_cast<uint64_t>(0.75 * static_cast<double>(random_config.get_random().get_random_uint64(start_point, random_length != -1 ? random_length : notes.size())));
						if (start_point == notes.size()) start_point = 0;
						int note_offset = total_cent_offset / abs(total_cent_offset);
						notes.back().offset_cents(note_offset);
						std::size_t fixer_loop_start = (random_length == -1 ? start_point : notes.size() - random_length);
						if (is_first_segment && note_config.includes_start_note() && fixer_loop_start == 0) fixer_loop_start++;
						std::size_t fixer_loop_end = notes.size();
						if (is_last_segment && note_config.includes_end_note()) fixer_loop_end--;
						for (uint64_t i = fixer_loop_start; i < fixer_loop_end; i++) notes[i].offset_cents(note_offset);
					}
				}
			}
			break;
		}
		default: {}
	}
	return notes;
}

void NoteProgression::apply_vibrato(vector<Note>& notes)
{
	double start_vibrato = 0;
	auto& vibrato_config = this->config.get_vibrato_config();
	if (vibrato_config.get_fade_distance() <= 2 && vibrato_config.get_start_direction() != Direction::NONE) start_vibrato = vibrato_config.get_start_direction() == Direction::POSITIVE ? vibrato_config.get_amount() : -vibrato_config.get_amount();
	else if (vibrato_config.get_start_direction() == Direction::POSITIVE) start_vibrato = vibrato_config.get_amount();
	else if (vibrato_config.get_start_direction() == Direction::NEGATIVE) start_vibrato = -vibrato_config.get_amount();
	const double end_vibrato = vibrato_config.get_direction() == Direction::NEGATIVE ? -vibrato_config.get_amount() : vibrato_config.get_amount();
	bool reached_end = false;
	for (int64_t i = 0; i < notes.size(); i++)
	{
		int current_vibrato;
		if (!reached_end && (i + vibrato_config.get_fade_distance()) >= notes.size())
		{
			vibrato_config.set_fade_distance(static_cast<int>(notes.size() - i));
			reached_end = true;
		}
		if (vibrato_config.get_fade_distance() <= 2) current_vibrato = static_cast<int>(static_cast<int>(((i % 2) * 2) - 1) * start_vibrato);
		else if (i % (vibrato_config.get_fade_distance() * 2) < vibrato_config.get_fade_distance()) current_vibrato = static_cast<int>(std::round(static_cast<double>(-(i % vibrato_config.get_fade_distance())) / (vibrato_config.get_fade_distance() - 1) * (start_vibrato - end_vibrato) + start_vibrato));
		else current_vibrato = static_cast<int>(std::round(static_cast<double>(-(i % vibrato_config.get_fade_distance())) / (vibrato_config.get_fade_distance() - 1) * (end_vibrato - start_vibrato) + end_vibrato));
		notes[i].offset_cents(current_vibrato);
	}
}

void NoteProgression::main()
{
	int offset = 2;
	auto& note_config = this->config.get_note_config();
	if (note_config.includes_start_note()) offset--;
	if (note_config.includes_end_note()) offset--;
	vector<Note> notes = get_note_progression(note_config.get_start(), note_config.get_end(), note_config.get_length(), offset);
	auto& output_config = config.get_output_config();
	if (auto& vibrato_config = this->config.get_vibrato_config(); vibrato_config.get_amount() > 0)
	{
		if (!output_config.is_no_output() && output_config.is_debug()) cout << "Applying vibrato of +/- " << vibrato_config.get_amount() << " to generated progression..." << endl;
		apply_vibrato(notes);
	}
	if (auto& nbs_config = this->config.get_nbs_config(); !nbs_config.is_enabled()) print_output(notes);
	else
	{
		std::filesystem::path user_home = string(getenv("USERPROFILE"));
		std::filesystem::path full_path = user_home;
		int count = 0;
		if (!std::filesystem::exists(user_home / "Note Progressions")) std::filesystem::create_directory(full_path / "Note Progressions");
		do
		{
			full_path = user_home / "Note Progressions" / ("note-progression-" + std::to_string(count + 1) + ".nbs");
			count++;
		}
		while (count < MAX_NOTE_PROGRESSIONS && exists(full_path));
		if (count == MAX_NOTE_PROGRESSIONS)
		{
			cerr << "Error: Unable to generate NBS file!" << endl;
			cerr << "To export, please clear your Note Progressions folder of \"note-progression-{index}.nbs\" files." << endl;
			cerr << "Textual representation: " << endl << endl;
			print_output(notes);
			return;
		}
		NBSFile file(&config, full_path.string(), nbs_config.get_nbs_version(), 33, note_config.get_length(), nbs_config.get_custom_instrument_index());
		file.fill_header();
		file.write_notes(notes, offset);
		file.fill_layer_data();
		file.write_custom_instruments(note_config.get_instrument());
		file.save();
		int delay_ms = this->config.get_delay();
		if (!output_config.is_no_output())
		{
			cout << "File successfully saved as \"" << full_path.string() << "\"" << endl;
			if (int seconds = static_cast<int>(std::round(delay_ms / 1000.0)); seconds > 0) cout << "Closing in " << seconds << " second" << (seconds != 1 ? "s" : "") << "..." << endl;
		}
		if (delay_ms > 0) Sleep(delay_ms);
	}
}
