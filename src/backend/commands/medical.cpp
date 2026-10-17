#include "pch.h"
#include "backend/commands.hpp"

namespace
{
	void CureAllAfflictions()
	{
		if (void* o = Comp(&GM_GetFrostbite)) WriteBool(reinterpret_cast<uintptr_t>(o), Offsets::FrostbiteSuppress, true);
		if (void* o = Comp(&GM_GetHypothermia))
		{
			uintptr_t a = reinterpret_cast<uintptr_t>(o);
			WriteBool(a, Offsets::HypothermiaActive, false);
			WriteBool(a, Offsets::HypothermiaSuppress, true);
		}
		if (void* o = Comp(&GM_GetInfection))
		{
			uintptr_t a = reinterpret_cast<uintptr_t>(o);
			ClearManagedList(ReadPtr(a, Offsets::InfectionLocations));
			ClearManagedList(ReadPtr(a, Offsets::InfectionElapsedHours));
		}
		if (void* o = Comp(&GM_GetInfectionRisk))
		{
			uintptr_t a = reinterpret_cast<uintptr_t>(o);
			for (uintptr_t off : { Offsets::InfectionRiskLocations, Offsets::InfectionRiskElapsedHours })
				ClearManagedList(ReadPtr(a, off));
		}
		if (void* o = Comp(&GM_GetSprainedAnkle))
		{
			uintptr_t a = reinterpret_cast<uintptr_t>(o);
			ClearManagedList(ReadPtr(a, Offsets::SprainedAnkleLocations));
			ClearManagedList(ReadPtr(a, Offsets::SprainedAnkleElapsedHours));
		}
		if (void* o = Comp(&GM_GetSprainedWrist))
		{
			uintptr_t a = reinterpret_cast<uintptr_t>(o);
			WriteBool(a, Offsets::SprainedWristNoSprainForced, true);
			ClearManagedList(ReadPtr(a, Offsets::SprainedWristLocations));
		}
		if (void* o = Comp(&GM_GetBloodLoss))
		{
			uintptr_t a = reinterpret_cast<uintptr_t>(o);
			WriteBool(a, Offsets::BloodLossForceNoDamage, true);
			ClearManagedList(ReadPtr(a, Offsets::BloodLossLocations));
		}
		if (void* o = Comp(&GM_GetBurns)) WriteBool(reinterpret_cast<uintptr_t>(o), Offsets::BurnsActive, false);
		if (void* o = Comp(&GM_GetBurnsElectric)) WriteBool(reinterpret_cast<uintptr_t>(o), Offsets::BurnsElectricActive, false);
		if (void* o = Comp(&GM_GetFoodPoisoning)) WriteBool(reinterpret_cast<uintptr_t>(o), Offsets::FoodPoisoningActive, false);
		if (void* o = Comp(&GM_GetDysentery)) WriteBool(reinterpret_cast<uintptr_t>(o), Offsets::DysenteryActive, false);
		if (void* o = Comp(&GM_GetIntestinalParasites))
		{
			uintptr_t a = reinterpret_cast<uintptr_t>(o);
			WriteBool(a, Offsets::ParasitesHas, false);
			WriteBool(a, Offsets::ParasitesRisk, false);
		}
		if (void* o = Comp(&GM_GetCabinFever))
		{
			uintptr_t a = reinterpret_cast<uintptr_t>(o);
			WriteBool(a, Offsets::CabinFeverActive, false);
			WriteBool(a, Offsets::CabinFeverRiskActive, false);
		}
		if (void* o = Comp(&GM_GetBrokenRib)) ClearManagedList(ReadPtr(reinterpret_cast<uintptr_t>(o), Offsets::BrokenRibLocations));
		if (void* o = Comp(&GM_GetChemicalPoisoning)) WriteFloat(reinterpret_cast<uintptr_t>(o), Offsets::ChemPoisonToxicity, 0.0f);
	}

	REGISTER_COMMAND_AS(no_frostbite, bool_field_command, "Medical", "No Frostbite", &GM_GetFrostbite, Offsets::FrostbiteSuppress, true)
	REGISTER_COMMAND_AS(no_hypothermia, bool_field_command, "Medical", "No Hypothermia", &GM_GetHypothermia, Offsets::HypothermiaActive, false)
	REGISTER_COMMAND_AS(no_hypothermia2, bool_field_command, "Medical", "Hypothermia Cure", &GM_GetHypothermia, Offsets::HypothermiaSuppress, true)
	REGISTER_COMMAND_AS(no_burns, bool_field_command, "Medical", "No Burns", &GM_GetBurns, Offsets::BurnsActive, false)
	REGISTER_COMMAND_AS(no_electric_burns, bool_field_command, "Medical", "No Electric Burns", &GM_GetBurnsElectric, Offsets::BurnsElectricActive, false)
	REGISTER_COMMAND_AS(no_food_poisoning, bool_field_command, "Medical", "No Food Poisoning", &GM_GetFoodPoisoning, Offsets::FoodPoisoningActive, false)
	REGISTER_COMMAND_AS(no_dysentery, bool_field_command, "Medical", "No Dysentery", &GM_GetDysentery, Offsets::DysenteryActive, false)
	REGISTER_COMMAND_AS(no_parasites, bool_field_command, "Medical", "No Intestinal Parasites", &GM_GetIntestinalParasites, Offsets::ParasitesHas, false)
	REGISTER_COMMAND_AS(no_parasite_risk, bool_field_command, "Medical", "No Parasite Risk", &GM_GetIntestinalParasites, Offsets::ParasitesRisk, false)
	REGISTER_COMMAND_AS(no_cabin_fever, bool_field_command, "Medical", "No Cabin Fever", &GM_GetCabinFever, Offsets::CabinFeverActive, false)
	REGISTER_COMMAND_AS(no_cabin_fever_risk, bool_field_command, "Medical", "No Cabin Fever Risk", &GM_GetCabinFever, Offsets::CabinFeverRiskActive, false)
	REGISTER_COMMAND_AS(blood_loss_no_damage, bool_field_command, "Medical", "No Blood Loss", &GM_GetBloodLoss, Offsets::BloodLossForceNoDamage, true)
	REGISTER_COMMAND_AS(wrist_no_sprain, bool_field_command, "Medical", "No Sprained Wrist", &GM_GetSprainedWrist, Offsets::SprainedWristNoSprainForced, true)
	REGISTER_COMMAND_AS(no_suffocation, bool_field_command, "Medical", "No Suffocation", &GM_GetSuffocating, Offsets::SuffocatingBlock, true)
	REGISTER_COMMAND_AS(well_fed_on, bool_field_command, "Medical", "Well Fed", &GM_GetWellFed, Offsets::WellFedActive, true)
	REGISTER_COMMAND_AS(sprain_protection_on, bool_field_command, "Medical", "Sprain Protection", &GM_GetSprainProtection, Offsets::SprainProtectionHas, true)

	REGISTER_COMMAND_AS(no_infection, clear_lists_command, "Medical", "No Infection", &GM_GetInfection,
		{ Offsets::InfectionLocations, Offsets::InfectionElapsedHours })
	REGISTER_COMMAND_AS(no_infection_risk, clear_lists_command, "Medical", "No Infection Risk", &GM_GetInfectionRisk,
		{ Offsets::InfectionRiskLocations, Offsets::InfectionRiskElapsedHours })
	REGISTER_COMMAND_AS(no_sprained_ankle, clear_lists_command, "Medical", "No Sprained Ankle", &GM_GetSprainedAnkle,
		{ Offsets::SprainedAnkleLocations, Offsets::SprainedAnkleElapsedHours })
	REGISTER_COMMAND_AS(no_all_sprains, clear_lists_command, "Medical", "No Sprains (Wrist)", &GM_GetSprainedWrist,
		{ Offsets::SprainedWristLocations })
	REGISTER_COMMAND_AS(no_broken_rib, clear_lists_command, "Medical", "No Broken Ribs", &GM_GetBrokenRib,
		{ Offsets::BrokenRibLocations })

	REGISTER_COMMAND_AS(cure_all_action, action_command, "Medical", "Cure All Afflictions", CureAllAfflictions)
}
