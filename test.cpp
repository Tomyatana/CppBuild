#include "cpp-build.h"

int main(void) {
	CppBuild::Build build;
	std::shared_ptr<CppBuild::Compile> hola = build.addExe("Hola");
	hola->AddSource("hola.cpp");
}
