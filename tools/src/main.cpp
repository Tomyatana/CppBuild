#include <cstdlib>
#include <format>
#include <filesystem>
#include <iostream>

#define CPP_BUILD_CACHE_DIR ".cpp-build-cache"

#define CPP_BUILD_SOURCE_NAME "build.cpp"
#define CPP_BUILD_OUTPUT_NAME "build"

#define CPP_BUILD_COMPILE_FMT "/usr/bin/g++ --std=c++23 -O2 {} -o {}/{}"

const std::string cpp_build_compile = std::format(CPP_BUILD_COMPILE_FMT, CPP_BUILD_SOURCE_NAME, CPP_BUILD_CACHE_DIR, CPP_BUILD_OUTPUT_NAME);
const std::filesystem::path cpp_build_cache(CPP_BUILD_CACHE_DIR);

int main(int argc, char* argv[]) {
	if (std::filesystem::exists(cpp_build_cache)) {
		std::cout << "exists!";
	}

	std::cout << cpp_build_compile;
	//std::system(cpp_build_compile.c_str());
}
