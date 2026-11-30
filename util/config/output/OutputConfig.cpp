#include "OutputConfig.h"

bool OutputConfig::is_no_output() const
{
	return no_output;
}

void OutputConfig::set_no_output(const bool output)
{
	no_output = output;
}

bool OutputConfig::is_debug() const
{
	return debug;
}

void OutputConfig::set_debug(const bool debug)
{
	this->debug = debug;
}
