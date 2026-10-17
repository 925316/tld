#include "pch.h"
#include "backend/commands.hpp"

namespace
{
	// Pushes a skill's points high enough to max its tier.
	class skill_max : public command
	{
	public:
		skill_max(const char* name, GameComponentGetter* getter)
			: command("Skills", name)
			, m_getter(getter)
		{
		}

		void on_tick() override
		{
			void* skill = Comp(m_getter);
			if (skill && Skill_SetPoints) Skill_SetPoints(skill, m_points, 0, nullptr);
		}

		void on_menu() override
		{
			ImGui::SliderInt("Points", &m_points, 100, 500000);
		}

	private:
		GameComponentGetter* m_getter;
		int m_points = 100000;
	};

	void MaxAllSkills()
	{
		GameComponentGetter* getters[] = {
			&GM_GetSkillFireStarting, &GM_GetSkillCarcassHarvesting, &GM_GetSkillCooking,
			&GM_GetSkillIceFishing, &GM_GetSkillRifle, &GM_GetSkillArchery,
			&GM_GetSkillClothingRepair, &GM_GetSkillRevolver, &GM_GetSkillGunsmithing,
		};
		for (GameComponentGetter* getter : getters)
		{
			if (void* skill = Comp(getter))
			{
				if (Skill_SetPoints) Skill_SetPoints(skill, 100000, 0, nullptr);
			}
		}
	}

	REGISTER_COMMAND_AS(skill_firestarting, skill_max, "Firestarting", &GM_GetSkillFireStarting)
	REGISTER_COMMAND_AS(skill_carcass_harvesting, skill_max, "Carcass Harvesting", &GM_GetSkillCarcassHarvesting)
	REGISTER_COMMAND_AS(skill_cooking, skill_max, "Cooking", &GM_GetSkillCooking)
	REGISTER_COMMAND_AS(skill_ice_fishing, skill_max, "Ice Fishing", &GM_GetSkillIceFishing)
	REGISTER_COMMAND_AS(skill_rifle, skill_max, "Rifle", &GM_GetSkillRifle)
	REGISTER_COMMAND_AS(skill_archery, skill_max, "Archery", &GM_GetSkillArchery)
	REGISTER_COMMAND_AS(skill_clothing_repair, skill_max, "Clothing Repair", &GM_GetSkillClothingRepair)
	REGISTER_COMMAND_AS(skill_revolver, skill_max, "Revolver", &GM_GetSkillRevolver)
	REGISTER_COMMAND_AS(skill_gunsmithing, skill_max, "Gunsmithing", &GM_GetSkillGunsmithing)
	REGISTER_COMMAND_AS(max_all_skills_action, action_command, "Skills", "Max All Skills", MaxAllSkills)
}
