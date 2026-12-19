#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

class $modify(WaveAssistPlayer, PlayerObject) {
	void collidedWithObject(float dt, GameObject* obj, cocos2d::CCRect rect, bool p3) {
		auto mod = Mod::get();

		// Solo actúa en wave y contra bloques sólidos
		if (!mod->getSettingValue<bool>("enabled") || !m_isDart || !obj ||
			obj->getType() != GameObjectType::Solid) {
			return PlayerObject::collidedWithObject(dt, obj, rect, p3);
		}

		float maxFix = static_cast<float>(mod->getSettingValue<double>("max-correction"));

		auto pr = this->getObjectRect();
		auto orr = obj->getObjectRect();

		float halfH = pr.size.height / 2.f;
		float pc = pr.getMidY();
		float oc = orr.getMidY();

		float up = (orr.getMaxY() + halfH + 0.1f) - pc;   // lo que hay que subir
		float down = (orr.getMinY() - halfH - 0.1f) - pc; // lo que hay que bajar (negativo)

		// Primero intenta salir hacia donde ya estabas (arriba si el bloque está abajo)
		float first = (pc >= oc) ? up : down;
		float second = (pc >= oc) ? down : up;

		float delta = 0.f;
		bool ok = false;
		if (std::abs(first) <= maxFix) {
			delta = first;
			ok = true;
		} else if (std::abs(second) <= maxFix) {
			// "Si sube demasiado, baja"
			delta = second;
			ok = true;
		}

		if (!ok) {
			// Pared real: muere normal
			return PlayerObject::collidedWithObject(dt, obj, rect, p3);
		}

		this->setPositionY(this->getPositionY() + delta);
		m_yVelocity = 0;
	}
};
