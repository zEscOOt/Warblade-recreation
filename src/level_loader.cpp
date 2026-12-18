#include "level_loader.hpp"
#include "raylib-cpp.hpp"
#include "entity.hpp"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>

void LevelEvent::spawn(entityHandler& entities, spriteHandler& textures, int count, float spacingX) const
{
	for (int i = 0; i < count; i++)
	{
		entities.append(
			textures.loadSprite(spriteName.c_str(), ENEMY),
			{ x + (i * spacingX), y },
			statSpeed,
			statDamage,
			statHealth,
			moveType,
			score

		);
	}
}

static bool SortByTime(const LevelEvent& a, const LevelEvent& b)
{
	return a.timestamp < b.timestamp;
}

static std::string Trim(const std::string& value)
{
	const auto first = std::find_if_not(value.begin(), value.end(), [](unsigned char ch) {
		return std::isspace(ch);
	});
	const auto last = std::find_if_not(value.rbegin(), value.rend(), [](unsigned char ch) {
		return std::isspace(ch);
	}).base();
	return first < last ? std::string(first, last) : std::string{};
}

std::vector<LevelEvent> LoadLevelEvents(const std::string& filePath)
{
	std::vector<LevelEvent> events;
	std::ifstream file(filePath);

	if (!file.is_open())
	{
		TraceLog(LOG_WARNING, "Could not open level file: %s", filePath.c_str());
		return events;
	}

	std::string line;
	std::getline(file, line);

	while (std::getline(file, line))
	{
		if (line.empty()) continue;
		if (line.back() == '\r') line.pop_back();

		std::stringstream ss(line);
		std::string cols[10];

		for (int i = 0; i < 10; i++)
		{
			std::getline(ss, cols[i], ',');
			cols[i] = Trim(cols[i]);
		}

		LevelEvent ev;
		ev.timestamp = std::stof(cols[0]);
		ev.action = cols[1];
		ev.target = cols[2];
		ev.x = std::stof(cols[3]);
		ev.y = std::stof(cols[4]);
		ev.statSpeed = std::stof(cols[5]);
		ev.statDamage = std::stoi(cols[6]);
		ev.statHealth = std::stoi(cols[7]);
		ev.moveType = cols[8].empty() ? "DOWN" : cols[8];
		ev.spriteName = ev.target + ".png";
		ev.score = cols[9].empty() ? 100 : std::stoi(cols[9]);


		events.push_back(ev);
	}

	std::sort(events.begin(), events.end(), SortByTime);
	return events;
}