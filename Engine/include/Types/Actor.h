#pragma once

#include "Types/Object.h"

namespace Engine
{
	class Actor : public Object
	{
	public:
		Actor();
		virtual ~Actor() = default;
	};
}