#include "stdafx.hpp"
#include "backend/command.hpp"
#include "game/abi.hpp"
#include "hooking/hook.hpp"

namespace
{
	command* g_self = nullptr;

	fire_manager_calculate_fire_start_success o_fire_start = nullptr;
	panel_repair_get_chance_success o_repair = nullptr;
	examine_roll_for_action_success o_examine = nullptr;
	ice_fishing_hole_on_active_fishing_complete o_fishing = nullptr;

	float __fastcall hk_fire_start(void* _this, void* starter, void* fuel, void* accel, void* method)
	{
		hook_scope scope;
		if (g_self->is_enabled()) return 100.0f;
		return o_fire_start(_this, starter, fuel, accel, method);
	}

	float __fastcall hk_repair(void* _this, void* method)
	{
		hook_scope scope;
		if (g_self->is_enabled()) return 100.0f;
		return o_repair(_this, method);
	}

	bool __fastcall hk_examine(void* _this, float base_skill_chance, void* method)
	{
		hook_scope scope;
		if (g_self->is_enabled()) return true;
		return o_examine(_this, base_skill_chance, method);
	}

	void __fastcall hk_fishing(void* _this, bool success, bool player_cancel, float progress, void* method)
	{
		hook_scope scope;
		if (g_self->is_enabled() && !player_cancel)
		{
			success = true;
		}
		o_fishing(_this, success, player_cancel, progress, method);
	}

	class always_succeed : public command
	{
	public:
		always_succeed() : command("Player", "Always Succeed")
		{
			g_self = this;
		}

		void on_startup(uintptr_t) override
		{
			install_hook(rva::fire_manager_calculate_fire_start_success, hk_fire_start, reinterpret_cast<void**>(&o_fire_start), "FireManager.CalculateFireStartSuccess");
			install_hook(rva::panel_repair_get_chance_success, hk_repair, reinterpret_cast<void**>(&o_repair), "Panel_Repair.GetChanceSuccess");
			install_hook(rva::examine_roll_for_action_success, hk_examine, reinterpret_cast<void**>(&o_examine), "Panel_Inventory_Examine.RollForActionSuccess");
			install_hook(rva::ice_fishing_hole_on_active_fishing_complete, hk_fishing, reinterpret_cast<void**>(&o_fishing), "IceFishingHole.OnActiveFishingComplete");
		}

		void on_shutdown() override
		{
			g_self = nullptr;
			o_fire_start = nullptr;
			o_repair = nullptr;
			o_examine = nullptr;
			o_fishing = nullptr;
		}

		const char* hint() const override { return "forces fire starting, repairs, examining, and fishing to succeed"; }
	};

	REGISTER_COMMAND(always_succeed)
}
