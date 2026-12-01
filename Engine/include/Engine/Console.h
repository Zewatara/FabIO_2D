#pragma once

#include <iostream>

#include <type_traits>
#include <typeinfo>
#include <string>
#include <vector>

namespace Engine
{
	//Engine console used for debugging.
	class Console
	{

	public:
		Console();
		~Console();

		Console(const Console&) = delete;
		Console& operator=(const Console&) = delete;

		static Console& Get();

		//Check if log value is directly sent to cout.
		template<typename T>
		struct is_standard_output : std::false_type {};

		template<>
		struct is_standard_output<short> : std::true_type {};

		template<>
		struct is_standard_output<int> : std::true_type {};

		template<>
		struct is_standard_output<float> : std::true_type {};

		template<>
		struct is_standard_output<double> : std::true_type {};

		template<>
		struct is_standard_output<unsigned __int64> : std::true_type {};

		//check if log value is a std::vector
		template<typename T>
		struct is_vector : std::false_type {};

		template<typename T, typename Alloc>
		struct is_vector<std::vector<T, Alloc>> : std::true_type {};

		// Writes supported values to the console.
		template<typename T>
		void Log(const T& content)
		{
			if constexpr (is_standard_output<T>::value)
			{
				std::cout << content << "\n";
			}
			else if constexpr (std::is_same_v<T, bool>)
			{
				std::cout << std::boolalpha << content << "\n";
			}
			else if constexpr (std::is_convertible_v<const T&, std::string>)
			{
				std::cout << content << "\n";
			}
			else if constexpr (is_vector<T>::value)
			{
				std::cout << "[";

				for (size_t i = 0; i < content.size(); ++i)
				{
					if (i > 0)
						std::cout << ", ";

					std::cout << content[i];
				}

				std::cout << "]\n";
			}
			else
			{
				Warning("Trying to log unsupported type: " + std::string(typeid(T).name()));
			}
		}

		//Writes warnings to the console.
		void Warning(const std::string& input);
		//Writes errors to the console.
		void Error(const std::string& input);
		//Writes system messages to the console.
		void System(const std::string& input);

	private:
		std::string colorDefaultLB = "\033[0m\n";
		std::string colorEngine = "\033[36m";
		std::string colorWarning = "\033[33m";
		std::string colorError = "\033[31m";
	};
}