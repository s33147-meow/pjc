#include "../components/transformcomponent.hpp"

class FlyingTransformComponent : public TransformComponent {
	public:
		float levitationRadius;
		FlyingTransformComponent(float x, float y, float levitationRadius)
			: TransformComponent(x, y), levitationRadius(levitationRadius) {}
		sf::Vector2f position() override;

		// void frame(float deltaTime) override;
		void shake(float duration);

	private:
		float m_shakeUntil;
};
