#include "stdafx.hpp"
#include "backend/commands.hpp"

namespace
{
	class mute_voice : public command
	{
	public:
		bool restores_writes() const override { return true; }

		mute_voice() : command("Audio", "Mute Non-Critical Voice") {}

		const char* hint() const override { return "blocks non-critical voice lines while enabled"; }

		void on_tick() override
		{
			void* voice = comp(&gm_get_player_voice);
			if (voice) write_float(reinterpret_cast<uintptr_t>(voice), 0x4C, 1.0e9f); // m_BlockNonCriticalLineTime
		}
	};

	class voice_interval : public command
	{
	public:
		bool restores_writes() const override { return true; }

		voice_interval() : command("Audio", "Non-Critical Voice Interval") {}

		const char* hint() const override { return "sets the interval between non-critical voice lines in seconds"; }

		void on_tick() override
		{
			void* voice = comp(&gm_get_player_voice);
			if (voice) write_float(reinterpret_cast<uintptr_t>(voice), 0x30, m_interval);
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Seconds", &m_interval, 0.0f, 300.0f, "%.0f"));
		}

	private:
		float m_interval = 120.0f;
	};

	REGISTER_COMMAND(mute_voice)
	REGISTER_COMMAND(voice_interval)
}
