#include "../cpp-build.h"

int main(void) {
	CppBuild::Build build(CppBuild::gxx);
	std::shared_ptr<CppBuild::Compile> hola = build.addExe("Hola", CppBuild::Language::CXX);
	hola->addSource("src/main.cpp");
	hola->addSource("src/hola.cpp");

	hola->linkLibrary("ncursesw");

	hola->setIncludeDir("include");

	build.setExeOutputdir("build/out");
}
