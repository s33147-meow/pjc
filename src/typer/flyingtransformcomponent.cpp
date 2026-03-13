#include "flyingtransformcomponent.hpp"
#include "../entity.hpp"
#include "../game.hpp"
#include <math.h>

sf::Vector2f FlyingTransformComponent::position() {
	double time = entity().game().eve().time();
	float dx = std::sin(time) * levitationRadius;
	float dy = std::cos(time) * levitationRadius;
	if (m_shakeUntil > time) {
		dx += ((rand() % 100 - 50) / 100.0) * levitationRadius;
		dy += ((rand() % 100 - 50) / 100.0) * levitationRadius;
	}

	return sf::Vector2f(x + dx, y + dy);
}

void FlyingTransformComponent::shake(float duration) { m_shakeUntil = entity().game().eve().time() + duration; }
