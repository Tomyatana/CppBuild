#include <cstdlib>
#include <format>
#include <filesystem>
#include <iostream>

#define CPP_BUILD_CACHE_DIR ".cpp-build-cache"

#define CPP_BUILD_SOURCE_NAME "build.cpp"
#define CPP_BUILD_OUTPUT_NAME "build"
#define CPP_BUILD_SOURCE_EXPANDED_NAME "build.exp.cpp"
#define CPP_BUILD_SOURCE_EXPANDED_NAME_FRESH "build.exp.fresh.cpp"

#define CPP_BUILD_COMPILE_FMT "/usr/bin/g++ --std=c++23 -O2 {} -o {}/{}"
#define CPP_BUILD_EXPAND_CMD "/usr/bin/g++ --std=c++23 -E {} -o {}"

#define DIFF_CMD "diff -q {} {} 1> /dev/null"

const std::string cpp_build_compile = std::format(CPP_BUILD_COMPILE_FMT, CPP_BUILD_SOURCE_NAME, CPP_BUILD_CACHE_DIR, CPP_BUILD_OUTPUT_NAME);

const std::filesystem::path cpp_build_cache(CPP_BUILD_CACHE_DIR);
const std::filesystem::path cpp_build_out = cpp_build_cache.string() + "/" + CPP_BUILD_OUTPUT_NAME;
const std::filesystem::path cpp_build_src(CPP_BUILD_SOURCE_NAME);

const std::filesystem::path cpp_build_cached_src = cpp_build_cache.string() + "/" + CPP_BUILD_SOURCE_EXPANDED_NAME;
const std::filesystem::path cpp_build_cached_src_fresh = cpp_build_cache.string() + "/" + CPP_BUILD_SOURCE_EXPANDED_NAME_FRESH;

const std::string cpp_build_expand = std::format(CPP_BUILD_EXPAND_CMD, cpp_build_src.string(), cpp_build_cached_src_fresh.string());

const std::string diff_check = std::format(DIFF_CMD, cpp_build_cached_src.string(), cpp_build_cached_src_fresh.string());

bool cacheOutdated() {
	std::system(cpp_build_expand.c_str());
	if (std::filesystem::exists(cpp_build_cached_src)) {
		return std::system(diff_check.c_str());
	}
	return true;
}

void replaceCachedSrc() {
	if (std::filesystem::exists(cpp_build_cached_src)) {
		std::filesystem::remove(cpp_build_cached_src);
	}
	std::filesystem::copy_file(cpp_build_cached_src_fresh, cpp_build_cached_src);
}

int main(int argc, char* argv[]) {
	if (std::filesystem::exists(cpp_build_cache)) {
		if (!std::filesystem::exists(cpp_build_out) || cacheOutdated()) {
			std::cout << "Cache outdated, rebuilding...\n";
			std::cout << cpp_build_compile;
			std::system(cpp_build_compile.c_str());
			replaceCachedSrc();
		}
	} else {
		std::filesystem::create_directory(cpp_build_cache);
		replaceCachedSrc();
		std::system(cpp_build_compile.c_str());
		std::cout << cpp_build_compile << '\n';
	}

	std::cout << "Compile? [Y/n] ";
	int c;
	c = getc(stdin);

	if (c != 'n') return std::system(cpp_build_out.c_str());
}
