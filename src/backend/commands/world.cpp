#include "pch.h"
#include "backend/commands.hpp"
#include "core/camera.h"
#include "core/tracking.h"

namespace
{
	template<typename F>
	void ForEachCorpse(F&& func)
	{
		Tracking::GearList().for_each([&](void* gi)
			{
				if (!gi) return;
				void* corpse = ReadPtr(reinterpret_cast<uintptr_t>(gi), Offsets::GearBodyHarvest);
				if (corpse) func(corpse);
			});
	}

	void TeleportTo(const Vector3& position)
	{
		void* pm = Comp(&GetPlayerManager);
		if (!pm || !PlayerManager_TeleportPlayer) return;
		PlayerManager_TeleportPlayer(pm, position, g_camera.rotation, nullptr);
	}

	class teleport_to_animal : public command
	{
	public:
		teleport_to_animal() : command("World", "Teleport To Nearest Animal") {}

		bool is_action() const override { return true; }

		void on_action() override
		{
			const Vector3 camPos = g_camera.position;
			void* best = nullptr;
			float bestDistance = 1.0e30f;
			Vector3 bestPosition{};

			Tracking::AiList().for_each([&](void* ai)
				{
					if (!ai) return;
					Vector3 position = GetWorldPosition(ai);
					float distance = Vector3_Distance(camPos, position);
					if (distance < bestDistance)
					{
						bestDistance = distance;
						best = ai;
						bestPosition = position;
					}
				});

			if (!best) return;
			bestPosition.y += 1.5f;
			TeleportTo(bestPosition);
		}
	};

	class teleport_forward : public command
	{
	public:
		teleport_forward() : command("World", "Teleport Forward") {}

		bool is_action() const override { return true; }

		void on_action() override
		{
			Vector3 forward = g_camera.Forward();
			Vector3 position = {
				g_camera.position.x + forward.x * m_distance,
				g_camera.position.y + forward.y * m_distance + 1.0f,
				g_camera.position.z + forward.z * m_distance,
			};
			TeleportTo(position);
		}

		void on_menu() override
		{
			ImGui::SliderFloat("Distance", &m_distance, 1.0f, 500.0f, "%.0f m");
		}

	private:
		float m_distance = 20.0f;
	};

	class teleport_up : public command
	{
	public:
		teleport_up() : command("World", "Teleport Up") {}

		bool is_action() const override { return true; }

		void on_action() override
		{
			Vector3 position = g_camera.position;
			position.y += 25.0f;
			TeleportTo(position);
		}
	};

	class corpses_never_freeze : public command
	{
	public:
		corpses_never_freeze() : command("World", "Corpses Never Freeze") {}

		void on_tick() override
		{
			ForEachCorpse([](void* corpse)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(corpse);
					WriteBool(a, Offsets::CorpseFrozen, false);
					WriteBool(a, Offsets::CorpseAllowFreezing, false);
					WriteFloat(a, Offsets::CorpsePercentFrozen, 0.0f);
				});
		}
	};

	class corpses_never_decay : public command
	{
	public:
		corpses_never_decay() : command("World", "Corpses Never Decay") {}

		void on_tick() override
		{
			ForEachCorpse([](void* corpse)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(corpse);
					WriteBool(a, Offsets::CorpseAllowDecay, false);
					WriteFloat(a, Offsets::CorpseCondition, 1.0f);
				});
		}
	};

	class corpses_fresh : public command
	{
	public:
		corpses_fresh() : command("World", "Corpses 100% Fresh") {}

		void on_tick() override
		{
			ForEachCorpse([](void* corpse)
				{
					WriteFloat(reinterpret_cast<uintptr_t>(corpse), Offsets::CorpseCondition, 1.0f);
				});
		}
	};

	REGISTER_COMMAND(teleport_to_animal)
	REGISTER_COMMAND(teleport_forward)
	REGISTER_COMMAND(teleport_up)
	REGISTER_COMMAND(corpses_never_freeze)
	REGISTER_COMMAND(corpses_never_decay)
	REGISTER_COMMAND(corpses_fresh)
}
