#include "stdafx.hpp"
#include "backend/commands.hpp"

namespace
{
	void cure_all_afflictions()
	{
		if (void* o = comp(&gm_get_frostbite)) write_bool(reinterpret_cast<uintptr_t>(o), offsets::frostbite_suppress, true);
		if (void* o = comp(&gm_get_hypothermia))
		{
			uintptr_t a = reinterpret_cast<uintptr_t>(o);
			write_bool(a, offsets::hypothermia_active, false);
			write_bool(a, offsets::hypothermia_suppress, true);
		}
		if (void* o = comp(&gm_get_infection))
		{
			uintptr_t a = reinterpret_cast<uintptr_t>(o);
			clear_managed_list(read_ptr(a, offsets::infection_locations));
			clear_managed_list(read_ptr(a, offsets::infection_elapsed_hours));
		}
		if (void* o = comp(&gm_get_infection_risk))
		{
			uintptr_t a = reinterpret_cast<uintptr_t>(o);
			for (uintptr_t off : { offsets::infection_risk_locations, offsets::infection_risk_elapsed_hours })
				clear_managed_list(read_ptr(a, off));
		}
		if (void* o = comp(&gm_get_sprained_ankle))
		{
			uintptr_t a = reinterpret_cast<uintptr_t>(o);
			clear_managed_list(read_ptr(a, offsets::sprained_ankle_locations));
			clear_managed_list(read_ptr(a, offsets::sprained_ankle_elapsed_hours));
		}
		if (void* o = comp(&gm_get_sprained_wrist))
		{
			uintptr_t a = reinterpret_cast<uintptr_t>(o);
			write_bool(a, offsets::sprained_wrist_no_sprain_forced, true);
			clear_managed_list(read_ptr(a, offsets::sprained_wrist_locations));
		}
		if (void* o = comp(&gm_get_blood_loss))
		{
			uintptr_t a = reinterpret_cast<uintptr_t>(o);
			write_bool(a, offsets::blood_loss_force_no_damage, true);
			clear_managed_list(read_ptr(a, offsets::blood_loss_locations));
		}
		if (void* o = comp(&gm_get_burns)) write_bool(reinterpret_cast<uintptr_t>(o), offsets::burns_active, false);
		if (void* o = comp(&gm_get_burns_electric)) write_bool(reinterpret_cast<uintptr_t>(o), offsets::burns_electric_active, false);
		if (void* o = comp(&gm_get_food_poisoning)) write_bool(reinterpret_cast<uintptr_t>(o), offsets::food_poisoning_active, false);
		if (void* o = comp(&gm_get_dysentery)) write_bool(reinterpret_cast<uintptr_t>(o), offsets::dysentery_active, false);
		if (void* o = comp(&gm_get_intestinal_parasites))
		{
			uintptr_t a = reinterpret_cast<uintptr_t>(o);
			write_bool(a, offsets::parasites_has, false);
			write_bool(a, offsets::parasites_risk, false);
		}
		if (void* o = comp(&gm_get_cabin_fever))
		{
			uintptr_t a = reinterpret_cast<uintptr_t>(o);
			write_bool(a, offsets::cabin_fever_active, false);
			write_bool(a, offsets::cabin_fever_risk_active, false);
		}
		if (void* o = comp(&gm_get_broken_rib)) clear_managed_list(read_ptr(reinterpret_cast<uintptr_t>(o), offsets::broken_rib_locations));
		if (void* o = comp(&gm_get_chemical_poisoning)) write_float(reinterpret_cast<uintptr_t>(o), offsets::chem_poison_toxicity, 0.0f);
	}

	REGISTER_COMMAND_AS(no_frostbite, bool_field_command, "Medical", "Suppress Frostbite", &gm_get_frostbite, offsets::frostbite_suppress, true,
		"suppresses frostbite every frame while enabled")
	REGISTER_COMMAND_AS(no_hypothermia, bool_field_command, "Medical", "No Hypothermia", &gm_get_hypothermia, offsets::hypothermia_active, false,
		"clears active hypothermia every frame while enabled")
	REGISTER_COMMAND_AS(no_hypothermia2, bool_field_command, "Medical", "Suppress Hypothermia", &gm_get_hypothermia, offsets::hypothermia_suppress, true,
		"suppresses hypothermia every frame while enabled")
	REGISTER_COMMAND_AS(no_burns, bool_field_command, "Medical", "No Burns", &gm_get_burns, offsets::burns_active, false,
		"clears active burns every frame while enabled")
	REGISTER_COMMAND_AS(no_electric_burns, bool_field_command, "Medical", "No Electric Burns", &gm_get_burns_electric, offsets::burns_electric_active, false,
		"clears active electric burns every frame while enabled")
	REGISTER_COMMAND_AS(no_food_poisoning, bool_field_command, "Medical", "No Food Poisoning", &gm_get_food_poisoning, offsets::food_poisoning_active, false,
		"clears food poisoning every frame while enabled")
	REGISTER_COMMAND_AS(no_dysentery, bool_field_command, "Medical", "No Dysentery", &gm_get_dysentery, offsets::dysentery_active, false,
		"clears dysentery every frame while enabled")
	REGISTER_COMMAND_AS(no_parasites, bool_field_command, "Medical", "No Intestinal Parasites", &gm_get_intestinal_parasites, offsets::parasites_has, false,
		"clears intestinal parasites every frame while enabled")
	REGISTER_COMMAND_AS(no_parasite_risk, bool_field_command, "Medical", "No Parasite Risk", &gm_get_intestinal_parasites, offsets::parasites_risk, false,
		"clears intestinal parasite risk every frame while enabled")
	REGISTER_COMMAND_AS(no_cabin_fever, bool_field_command, "Medical", "No Cabin Fever", &gm_get_cabin_fever, offsets::cabin_fever_active, false,
		"clears cabin fever every frame while enabled")
	REGISTER_COMMAND_AS(no_cabin_fever_risk, bool_field_command, "Medical", "No Cabin Fever Risk", &gm_get_cabin_fever, offsets::cabin_fever_risk_active, false,
		"clears cabin fever risk every frame while enabled")
	REGISTER_COMMAND_AS(blood_loss_no_damage, bool_field_command, "Medical", "No Blood Loss Damage", &gm_get_blood_loss, offsets::blood_loss_force_no_damage, true,
		"prevents blood loss damage every frame while enabled")
	REGISTER_COMMAND_AS(wrist_no_sprain, bool_field_command, "Medical", "Prevent Wrist Sprains", &gm_get_sprained_wrist, offsets::sprained_wrist_no_sprain_forced, true,
		"prevents new wrist sprains while enabled")
	REGISTER_COMMAND_AS(no_suffocation, bool_field_command, "Medical", "No Suffocation", &gm_get_suffocating, offsets::suffocating_block, true,
		"blocks suffocation every frame while enabled")
	REGISTER_COMMAND_AS(well_fed_on, bool_field_command, "Medical", "Well Fed", &gm_get_well_fed, offsets::well_fed_active, true,
		"keeps the Well Fed status active every frame while enabled")
	REGISTER_COMMAND_AS(sprain_protection_on, bool_field_command, "Medical", "Sprain Protection", &gm_get_sprain_protection, offsets::sprain_protection_has, true,
		"keeps sprain protection active every frame while enabled")

	REGISTER_COMMAND_AS(no_infection, clear_lists_command, "Medical", "No Infection", &gm_get_infection,
		{ offsets::infection_locations, offsets::infection_elapsed_hours },
		"clears infection locations and timers every frame while enabled")
	REGISTER_COMMAND_AS(no_infection_risk, clear_lists_command, "Medical", "No Infection Risk", &gm_get_infection_risk,
		{ offsets::infection_risk_locations, offsets::infection_risk_elapsed_hours },
		"clears infection risk locations and timers every frame while enabled")
	REGISTER_COMMAND_AS(no_sprained_ankle, clear_lists_command, "Medical", "No Sprained Ankle", &gm_get_sprained_ankle,
		{ offsets::sprained_ankle_locations, offsets::sprained_ankle_elapsed_hours },
		"clears sprained ankle locations and timers every frame while enabled")
	REGISTER_COMMAND_AS(no_all_sprains, clear_lists_command, "Medical", "Cure Sprained Wrist", &gm_get_sprained_wrist,
		{ offsets::sprained_wrist_locations },
		"clears sprained wrist locations every frame while enabled")
	REGISTER_COMMAND_AS(no_broken_rib, clear_lists_command, "Medical", "No Broken Ribs", &gm_get_broken_rib,
		{ offsets::broken_rib_locations },
		"clears broken rib locations every frame while enabled")

	REGISTER_COMMAND_AS(cure_all_action, action_command, "Medical", "Cure All Afflictions", cure_all_afflictions,
		"one click: clears all supported afflictions and suppresses frostbite and hypothermia")
}
