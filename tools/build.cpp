#include "../cpp-build.h"

int main(void) {
	CppBuild::Build b(CppBuild::gxx);

	b.setOutputdir("build", CppBuild::OutputType::Exe);

	auto executable = b.addExe("cpp-build", CppBuild::Language::CXX)
		.addSource("src/main.cpp")
		.setIncludeDir("include");
}
