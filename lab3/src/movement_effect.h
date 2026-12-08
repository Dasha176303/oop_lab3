#ifndef LAB3_MOVEMENT_EFFECT_H_
#define LAB3_MOVEMENT_EFFECT_H_
class MovementEffect {
 public:
	virtual bool BlocksMovement() const = 0;
	virtual ~MovementEffect() = 0;
};

inline MovementEffect::~MovementEffect() = default;

#endif
