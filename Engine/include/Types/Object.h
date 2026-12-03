#pragma once

namespace Engine
{
	class Object
	{

	public:
		virtual ~Object() = default;
	
	protected:
	virtual void Update(float deltaTime) { (void)deltaTime; }
	virtual void FixedUpdate(float fixedDelta) { (void)fixedDelta; }
	
	private:
	friend class Level;
	};
}