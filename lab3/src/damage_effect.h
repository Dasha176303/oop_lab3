#ifndef LAB3_DAMAGE_EFFECT_H_
#define LAB3_DAMAGE_EFFECT_H_
class DamageEffect {
 public:
	virtual int Absorb(int damage) = 0;
	virtual ~DamageEffect() = 0;
};

inline DamageEffect::~DamageEffect() = default;

#endif
