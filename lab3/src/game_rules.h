#ifndef LAB3_GAME_RULES_H_
#define LAB3_GAME_RULES_H_
#include <algorithm>
#include <random>
#include <stdexcept>
#include <vector>

class GameRules {
 public:
	enum Modifier {
		kOneAbility,
		kRandomStatus,
		kKeepStatuses,
		kNoUpgrades
	};
	GameRules(int difficulty = 1, const std::vector<Modifier>& modifiers = {})
			: difficulty_(difficulty), modifiers_(modifiers) {
		if (difficulty_ < 1 || difficulty_ > 3 ||
				static_cast<int>(modifiers_.size()) != difficulty_ - 1)
			throw std::invalid_argument("invalid game rules");
		for (Modifier modifier : modifiers_) {
			if (modifier < kOneAbility || modifier > kNoUpgrades ||
					std::count(modifiers_.begin(), modifiers_.end(), modifier) != 1)
				throw std::invalid_argument("invalid modifier");
		}
	}
	GameRules(int difficulty, std::mt19937& random) : difficulty_(difficulty) {
		if (difficulty_ < 1 || difficulty_ > 3)
			throw std::invalid_argument("invalid difficulty");
		std::vector<Modifier> options = {kOneAbility, kRandomStatus, kKeepStatuses, kNoUpgrades};
		std::shuffle(options.begin(), options.end(), random);
		for (int i = 0; i < difficulty_ - 1; ++i)
			modifiers_.push_back(options[i]);
	}
	int get_difficulty() const { return difficulty_; }
	const std::vector<Modifier>& get_modifiers() const { return modifiers_; }
	bool Has(Modifier modifier) const {
		for (Modifier current : modifiers_)
			if (current == modifier) return true;
		return false;
	}
	int EnemyStrength(int base) const {
		if (base < 1 || base > 1000000) throw std::invalid_argument("invalid enemy strength");
		const int percent = 50 + 25 * difficulty_;
		return std::max(1, std::min(1000000, base * percent / 100));
	}
 private:
	int difficulty_;
	std::vector<Modifier> modifiers_;
};
#endif
