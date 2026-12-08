#ifndef LAB3_ABILITY_H_
#define LAB3_ABILITY_H_
class Ability {
 public:
	virtual bool Use() = 0;
	virtual ~Ability() = 0;
};

inline Ability::~Ability() = default;

#endif
