#pragma once
class NBSConfig
{
	int version = -1;
	int custom_instrument_index = -1;
public:
	explicit NBSConfig() = default;
	[[nodiscard]] bool is_enabled() const;
	[[nodiscard]] int get_nbs_version() const;
	void set_nbs_version(int version);
	[[nodiscard]] int get_custom_instrument_index() const;
	void set_custom_instrument_index(int custom_instrument_index);
};