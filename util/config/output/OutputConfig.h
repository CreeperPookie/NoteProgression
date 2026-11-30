#pragma once

class OutputConfig
{
	bool no_output = false;
	bool debug = false;
public:
	explicit OutputConfig() = default;
	[[nodiscard]] bool is_no_output() const;
	void set_no_output(bool output);
	[[nodiscard]] bool is_debug() const;
	void set_debug(bool debug);
};
