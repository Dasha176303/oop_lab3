#ifndef LAB3_TURN_EFFECT_H_
#define LAB3_TURN_EFFECT_H_
class TurnEffect {
 public:
	virtual void Tick() = 0;
	virtual bool IsFresh() const = 0;
	virtual ~TurnEffect() = 0;
};

inline TurnEffect::~TurnEffect() = default;

#endif
