#pragma once

#include "Types/Object.h"

#include <string>

namespace Engine
{
	class Actor : public Object
	{
	public:
		virtual ~Actor() = default;

		struct creationProperties
		{
			std::string spriteSheet;
			short spriteXnum;
			short spriteYnum;
		};
	};
}