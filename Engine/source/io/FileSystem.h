#pragma once
#include <filesystem>
namespace my_eng {
	class FileSystem {
	public:
		std::filesystem::path GetExecFolder() const;
		std::filesystem::path GetAssetsFolder() const;
	};
}