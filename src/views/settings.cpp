#include "stdafx.hpp"
#include "views/settings.hpp"

#include "gui/fonts.hpp"
#include "gui/theme.hpp"
#include "gui/widgets.hpp"
#include "services/translation.hpp"
#include "version.hpp"
#include "views/language.hpp"

namespace
{
	void info_line(const char* text)
	{
		fonts::push(fonts::k_small);
		ImGui::PushStyleColor(ImGuiCol_Text, theme::vec4(theme::dim()));
		ImGui::TextUnformatted(text);
		ImGui::PopStyleColor();
		fonts::pop();
	}

	void info_pair(const char* label, const char* value)
	{
		fonts::push(fonts::k_small);
		ImGui::PushStyleColor(ImGuiCol_Text, theme::vec4(theme::dim()));
		ImGui::TextUnformatted(label);
		ImGui::PopStyleColor();

		ImGui::SameLine();
		ImGui::PushStyleColor(ImGuiCol_Text, theme::vec4(theme::text()));
		ImGui::TextUnformatted(value);
		ImGui::PopStyleColor();
		fonts::pop();
	}
}

namespace views::settings
{
	void draw()
	{
		widgets::section(services::translation::tr("LANGUAGE"));
		views::language::draw();

		widgets::section(services::translation::tr("MENU"));
		info_line(services::translation::tr("Press Insert to close the menu."));

		int count = 0;
		const theme::swatch* swatches = theme::swatches(count);
		const int active = theme::active();
		if (active >= 0 && active < count)
		{
			info_pair(services::translation::tr("Theme:"), swatches[active].m_name);
		}

		widgets::section(services::translation::tr("BUILD"));
		info_pair("sha", build_info::sha1);
		info_pair("branch", build_info::branch);
		info_pair("date", build_info::date);
		info_pair("subject", build_info::subject);
	}
}
