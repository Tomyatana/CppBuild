#include "../cpp-build.h"

int main(void) {
	CppBuild::Build b(CppBuild::gxx);
	auto exe = b.addExe("cpp-build", CppBuild::Language::CXX)
		.addSource("src/main.cpp")
		.setIncludeDir("include");
}
