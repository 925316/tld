#include "stdafx.hpp"
#include "backend/commands.hpp"

namespace
{
	void restore_needs()
	{
		if (void* f = comp(&get_fatigue)) write_float(reinterpret_cast<uintptr_t>(f), offsets::current_fatigue, 0.0f);
		if (void* fr = comp(&get_freezing)) write_float(reinterpret_cast<uintptr_t>(fr), offsets::current_freezing, 0.0f);
		if (void* h = comp(&get_hunger))
		{
			uintptr_t a = reinterpret_cast<uintptr_t>(h);
			write_float(a, offsets::current_calories, read_float(a, offsets::max_calories));
		}
		if (void* t = comp(&get_thirst)) write_float(reinterpret_cast<uintptr_t>(t), offsets::current_thirst, 0.0f);
	}

	// Suppresses the scent indicator through the game's own setter.
	class no_scent : public command
	{
	public:
		no_scent() : command("Needs", "No Scent") {}

		const char* hint() const override { return "suppresses the player's scent indicator every frame while enabled"; }

		void on_tick() override
		{
			void* inv = comp(&gm_get_inventory);
			if (!inv || !Inventory_SetSuppressScent) return;
			if (m_saved_inventory != inv)
			{
				m_saved_inventory = inv;
				m_saved_suppress = read_bool(reinterpret_cast<uintptr_t>(inv), offsets::inv_suppress_scent);
			}
			Inventory_SetSuppressScent(inv, true, nullptr);
		}

		void on_disable() override { restore(); }
		void on_shutdown() override { restore(); }

	private:
		void restore()
		{
			if (!m_saved_inventory) return;
			if (comp(&gm_get_inventory) == m_saved_inventory && Inventory_SetSuppressScent)
				Inventory_SetSuppressScent(m_saved_inventory, m_saved_suppress, nullptr);
			m_saved_inventory = nullptr;
		}

		void* m_saved_inventory = nullptr;
		bool m_saved_suppress = false;
	};

	REGISTER_COMMAND(no_scent)
	REGISTER_COMMAND_AS(restore_needs_action, action_command, "Needs", "Restore Needs", restore_needs,
		"one click: resets fatigue, freezing and thirst to zero and fills calories")

	REGISTER_COMMAND_AS(fatigue_rate_scale, float_slider_command, "Needs", "Fatigue Rate Scale", &get_player_manager,
		offsets::player_fatigue_rate_scale, 0.0f, 0.0f, 5.0f, "%.2f",
		"sets the fatigue rate multiplier to the slider amount every frame")
	REGISTER_COMMAND_AS(freezing_rate_scale, float_slider_command, "Needs", "Freezing Rate Scale", &get_player_manager,
		offsets::player_freezing_rate_scale, 0.0f, 0.0f, 5.0f, "%.2f",
		"sets the freezing rate multiplier to the slider amount every frame")

	REGISTER_COMMAND_AS(set_fatigue, float_slider_command, "Needs", "Set Fatigue", &get_fatigue,
		offsets::current_fatigue, 0.0f, 0.0f, 100.0f, "%.0f",
		"sets current fatigue to the slider value every frame while enabled")
	REGISTER_COMMAND_AS(set_max_fatigue, float_slider_command, "Needs", "Set Max Fatigue", &get_fatigue,
		offsets::max_fatigue, 100.0f, 10.0f, 500.0f, "%.0f",
		"sets max fatigue to the slider value every frame while enabled")
	REGISTER_COMMAND_AS(set_freezing, float_slider_command, "Needs", "Set Freezing", &get_freezing,
		offsets::current_freezing, 0.0f, 0.0f, 100.0f, "%.0f",
		"sets current freezing to the slider value every frame while enabled")
	REGISTER_COMMAND_AS(set_max_freezing, float_slider_command, "Needs", "Set Max Freezing", &get_freezing,
		offsets::max_freezing, 100.0f, 10.0f, 500.0f, "%.0f",
		"sets max freezing to the slider value every frame while enabled")
	REGISTER_COMMAND_AS(set_calories, float_slider_command, "Needs", "Set Calories", &get_hunger,
		offsets::current_calories, 2500.0f, 0.0f, 10000.0f, "%.0f",
		"sets current calories to the slider value every frame while enabled")
	REGISTER_COMMAND_AS(set_max_calories, float_slider_command, "Needs", "Set Max Calories", &get_hunger,
		offsets::max_calories, 2500.0f, 100.0f, 20000.0f, "%.0f",
		"sets max calories to the slider value every frame while enabled")
	REGISTER_COMMAND_AS(set_thirst, float_slider_command, "Needs", "Set Thirst", &get_thirst,
		offsets::current_thirst, 0.0f, 0.0f, 100.0f, "%.0f",
		"sets current thirst to the slider value every frame while enabled")
	REGISTER_COMMAND_AS(set_max_thirst, float_slider_command, "Needs", "Set Max Thirst", &get_thirst,
		offsets::max_thirst, 100.0f, 10.0f, 500.0f, "%.0f",
		"sets max thirst to the slider value every frame while enabled")
}
