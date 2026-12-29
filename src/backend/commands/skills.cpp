#include "stdafx.hpp"
#include "backend/commands.hpp"

namespace
{
	// Pushes a skill's points high enough to max its tier.
	class skill_max : public command
	{
	public:
		skill_max(const char* name, game_component_getter* getter, const char* hint)
			: command("Skills", name)
			, m_getter(getter)
			, m_hint(hint)
		{
		}

		const char* hint() const override { return m_hint; }

		void on_tick() override
		{
			void* skill = comp(m_getter);
			if (skill && skill_set_points) skill_set_points(skill, m_points, 0, nullptr);
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(int_slider_option("Points", &m_points, 100, 500000));
		}

	private:
		game_component_getter* m_getter;
		const char* m_hint = nullptr;
		int m_points = 100000;
	};

	void max_all_skills()
	{
		game_component_getter* getters[] = {
			&gm_get_skill_fire_starting, &gm_get_skill_carcass_harvesting, &gm_get_skill_cooking,
			&gm_get_skill_ice_fishing, &gm_get_skill_rifle, &gm_get_skill_archery,
			&gm_get_skill_clothing_repair, &gm_get_skill_revolver, &gm_get_skill_gunsmithing,
		};
		for (game_component_getter* getter : getters)
		{
			if (void* skill = comp(getter))
			{
				if (skill_set_points) skill_set_points(skill, 100000, 0, nullptr);
			}
		}
	}

	REGISTER_COMMAND_AS(skill_firestarting, skill_max, "Firestarting", &gm_get_skill_fire_starting, "while enabled, holds Firestarting at the slider points (default 100000 maxes it)")
	REGISTER_COMMAND_AS(skill_carcass_harvesting, skill_max, "Carcass Harvesting", &gm_get_skill_carcass_harvesting, "while enabled, holds Carcass Harvesting at the slider points (default 100000 maxes it)")
	REGISTER_COMMAND_AS(skill_cooking, skill_max, "Cooking", &gm_get_skill_cooking, "while enabled, holds Cooking at the slider points (default 100000 maxes it)")
	REGISTER_COMMAND_AS(skill_ice_fishing, skill_max, "Ice Fishing", &gm_get_skill_ice_fishing, "while enabled, holds Ice Fishing at the slider points (default 100000 maxes it)")
	REGISTER_COMMAND_AS(skill_rifle, skill_max, "Rifle", &gm_get_skill_rifle, "while enabled, holds Rifle at the slider points (default 100000 maxes it)")
	REGISTER_COMMAND_AS(skill_archery, skill_max, "Archery", &gm_get_skill_archery, "while enabled, holds Archery at the slider points (default 100000 maxes it)")
	REGISTER_COMMAND_AS(skill_clothing_repair, skill_max, "Clothing Repair", &gm_get_skill_clothing_repair, "while enabled, holds Clothing Repair at the slider points (default 100000 maxes it)")
	REGISTER_COMMAND_AS(skill_revolver, skill_max, "Revolver", &gm_get_skill_revolver, "while enabled, holds Revolver at the slider points (default 100000 maxes it)")
	REGISTER_COMMAND_AS(skill_gunsmithing, skill_max, "Gunsmithing", &gm_get_skill_gunsmithing, "while enabled, holds Gunsmithing at the slider points (default 100000 maxes it)")
	REGISTER_COMMAND_AS(max_all_skills_action, action_command, "Skills", "Max All Skills", max_all_skills, "sets 100000 points in all nine skills, pushing each to its maximum level")
}
