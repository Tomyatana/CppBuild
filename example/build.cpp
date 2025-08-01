#include "../cpp-build.h"

int main(void) {
	CppBuild::Build build(CppBuild::gxx);

	build.setExeOutputdir("build/out");

	build.addExe("Hola", CppBuild::Language::CXX)
		.addSource("src/main.cpp")
		.addSource("src/hola.cpp")
		.linkLibrary("ncursesw")
		.setIncludeDir("include");
}
