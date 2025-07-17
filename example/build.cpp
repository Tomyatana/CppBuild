#include "../cpp-build.h"

int main(void) {
	CppBuild::Build build(CppBuild::gxx);
	std::shared_ptr<CppBuild::Compile> hola = build.addExe("Hola", CppBuild::Language::CXX);
	hola->AddSource("src/main.cpp");
	hola->linkLibrary("ncursesw");

	build.setExeOutputdir("build/out");
}
