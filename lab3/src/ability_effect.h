#ifndef LAB3_ABILITY_EFFECT_H_
#define LAB3_ABILITY_EFFECT_H_
class AbilityEffect {
 public:
	virtual bool Consume() = 0;
	virtual ~AbilityEffect() = 0;
};

inline AbilityEffect::~AbilityEffect() = default;

#endif
