//
// Created by CreeperPookie on 4/2/2025.
//

#include "Utility.h"

#include <stdexcept>

double Utility::clamp(const double value, const double min, const double max)
{
	if (value < min) return min;
	else if (value > max) return max;
	else return value;
}

int Utility::square(const int x)
{
	return x * x;
}

int64_t Utility::square(const int64_t x)
{
	return x * x;
}

uint64_t Utility::square(const uint64_t x)
{
	return x * x;
}

double Utility::square(const double x)
{
	return x * x;
}

bool Utility::is_near(const double value, const double comparison, const double total_tolerance)
{
	return std::abs(value - comparison) <= std::abs(total_tolerance);
}

void Utility::replace_all(std::string& input, const std::string& search, const std::string& replacement)
{
	if (input.empty() || input.length() < search.length()) return;
	while (input.find(search) != std::string::npos)
	{
		const size_t pos = input.find(search);
		input.replace(pos, search.size(), replacement);
	}
}

vector<std::string> Utility::split(const std::string& input, const std::string& delimiter)
{
	std::vector<std::string> tokens;
	if (input.empty()) return tokens;
	size_t last_match = 0;
	while (input.find(delimiter, last_match) != std::string::npos)
	{
		const size_t match = input.find(delimiter, last_match);
		tokens.push_back(input.substr(last_match, match - last_match));
		last_match = match + delimiter.size();
	}
	tokens.push_back(input.substr(last_match));
	return tokens;
}

int Utility::string_to_int(const string& input, const bool use_full_string)
{
	size_t converted;
	if (const int output = std::stoi(input, &converted); use_full_string && converted != input.length()) throw std::invalid_argument("Converted string is not entirely an integer");
	else return output;
}

double Utility::string_to_double(const string& input, const bool use_full_string)
{
	size_t converted;
	if (const double output = std::stod(input, &converted); use_full_string && converted != input.length()) throw std::invalid_argument("Converted string is not entirely a double");
	else return output;
}