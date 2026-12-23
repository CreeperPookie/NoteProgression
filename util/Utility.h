#pragma once

#include <cstdint>
#include <vector>
#include <bits/basic_string.h>

using std::string;
using std::vector;

namespace Utility
{
	double clamp(double value, double min, double max);
	int square(int x);
	int64_t square(int64_t x);
	uint64_t square(uint64_t x);
	double square(double x);
	bool is_near(double value, double comparison, double total_tolerance);
	void replace_all(string& input, const string& search, const string& replacement);
	vector<string> split(const std::string& input, const string& delimiter = ",");
	int string_to_int(const string& input, bool use_full_string = true);
	double string_to_double(const string& input, bool use_full_string = true);
}
