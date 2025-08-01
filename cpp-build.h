#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <format>
#include <iostream>
#include <memory>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>
#include <fstream>

namespace CppBuild {

// TODO: Change exceptions into own error methods

class NoFileOrDirectory : public std::exception {
public:
	NoFileOrDirectory(const std::string& path) {
		std::cout << "CppBuild: No file or directory " << '"' << path << "\"\n";
	}
};

class DuplicateFile : public std::exception {
public:
	DuplicateFile(const std::string& path) {
		std::cout << "CppBuild: " << '"' << path << "\" is duplicate\n";
	}
};

class InvalidLanguage : public std::exception {
public:
	InvalidLanguage(const std::string& name) {
		std::cout << "CppBuild: Invalid language of artifact " << '"' << name << "\"\n";
	}
};

enum class PathType {
	File,
	Dir,
	Unknown,
};

class Path {
public:
	Path() {
		m_type = PathType::Unknown;
		m_path = "";
	}
	Path(const std::string& path) : m_path(path) {
		std::error_code ec;

		if (!std::filesystem::exists(path, ec)) {
			throw (NoFileOrDirectory(path));
		}

		if (!isReadable(path)) {
			throw (NoFileOrDirectory(path));
		}

		if (std::filesystem::is_directory(path)) {
			m_type = PathType::Dir;
		} else {
			m_type = PathType::File; 
		} // TODO: Make it check for other file types
	};

	PathType type() const {
		return m_type;
	}

	const std::string& path() const {
		return m_path;
	}

	bool operator==(const Path& other) {
		return m_path == other.path();
	}

	bool operator!=(const Path& other) {
		return m_path != other.path();
	}

private:
	std::string m_path;
	PathType m_type;

	static bool isReadable(const std::string& path) {
		auto status = std::filesystem::status(path);
		std::filesystem::perms perms = status.permissions();
		return 
			(perms & std::filesystem::perms::group_read) != std::filesystem::perms::none &&
			(perms & std::filesystem::perms::others_read) != std::filesystem::perms::none &&
			(perms & std::filesystem::perms::owner_read) != std::filesystem::perms::none;
	}
};


enum class OutputType {
	Exe,
	StaticLib,
	DynamicLib,
};

enum class Language {
	C, CXX
};

/*
* Object to compile
*/
class Compile {
public:
	constexpr Compile(const char* name, OutputType type, Language language) : m_name(name), m_type(type), m_language(language), m_standard(s_default_standard) {}
	Compile(const std::string& name, OutputType type, Language language) : m_name(name), m_type(type), m_language(language), m_standard(s_default_standard) {}

	Compile(const std::string name, OutputType type, Language language, const std::vector<Path>& sources) : Compile(name, type, language) {
		m_sources = sources;
	}

	constexpr OutputType type() const {
		return m_type;
	}

	constexpr const std::string& name() const {
		return m_name;
	};

	Compile& addSource(const std::string& path) {
		Path source(path);
		if (std::find(m_sources.begin(), m_sources.end(), source) != m_sources.end()) {
			throw DuplicateFile(path);
		}
		m_sources.push_back(source);
		return *this;
	}

	// TODO: Currently only supports system
	Compile& linkLibrary(const std::string& library) {
		if (std::find(m_linkages.begin(), m_linkages.end(), library) != m_linkages.end()) {
			throw DuplicateFile(library);
		}

		m_linkages.push_back(library);
		return *this;
	}
	
	Compile& setIncludeDir(const std::string& dir) {
		if (!std::filesystem::exists(dir)) {
			throw std::invalid_argument("No dir found");
		}

		if (std::find(m_include_dirs.begin(), m_include_dirs.end(), dir) != m_include_dirs.end()) {
			throw DuplicateFile(dir);
		}

		m_include_dirs.push_back(dir);
		return *this;
	}

	Compile& setStandard(const std::string& std) {
		m_standard = std;
		return *this;
	}

	const std::string getStandard() {
		return m_standard; 
	}

	const std::vector<Path>& sources() const {
		return m_sources;
	}

	const std::vector<std::string>& libs() const {
		return m_linkages;
	}

	const std::vector<std::string>& include_dirs() const {
		return m_include_dirs;
	}

protected:
	std::string m_name;
	std::vector<Path> m_sources;
	OutputType m_type;
	Language m_language;
	std::vector<std::string> m_linkages;
	std::vector<std::string> m_include_dirs;
	// TODO: Add propper std wrapper
	std::string m_standard;

	static inline const char* s_default_standard = "c++20";
};

/* 
* Compiler Wrapper
* Wraps a compiler cli with derivates of the class
*/
struct Compiler {
	const char* invoke_cmd;

	// need to specify space for all options

	const char* name_opt;
	const char* lib_opt;
	const char* lib_dir_opt;
	const char* lib_literal_name_opt;

	const char* inc_dir_opt;

	const char* obj_compile_opt;
	const char* debug_opt;

	const Language language;

	// TODO: Add propper standards wrapper
	const char* std_opt;

	// TODO: Support libs
};

/*
* g++ wrapper
*/
constexpr Compiler gxx = {
	.invoke_cmd = "/usr/bin/g++",
	.name_opt = "-o ",

	.lib_opt = "-l",
	.lib_dir_opt = "-L",
	.lib_literal_name_opt = "-l:",

	.inc_dir_opt = "-I",

	.obj_compile_opt = "-c",
	.debug_opt = "-g",
	.language = Language::CXX,
	.std_opt = "--std="
};

struct OutputDirs {
	std::string exe;
};

class Build {
public:
	constexpr Build(Compiler compiler) : m_compiler(compiler), m_project_path(std::filesystem::current_path().c_str()) {};
	~Build() {
		for (auto compile_unit : m_compile_units) {
			if (compile_unit == nullptr) return;

			if (m_output_dirs.exe.back() == '/') {
				m_output_dirs.exe.pop_back();
			}

			if (!std::filesystem::exists(m_output_dirs.exe)) {
				std::filesystem::create_directories(m_output_dirs.exe);
			}

			std::string cmd = gen_cmd(compile_unit);

			gen_ccjson(cmd);

			std::cout << cmd << '\n';
			std::system(cmd.c_str());
		}
	}

	void gen_ccjson(const std::string& cmd) {
		std::ofstream f("compile_commands.json");
		f << "[\n";
		for (auto cu : m_compile_units) {
			for (auto src : cu->sources()) {
				f << "{\n";
				std::string fmt = std::format("\"directory\": \"{}\",\n", m_project_path.c_str());
				f << fmt;
				fmt = std::format("\"command\": \"{}\",\n", cmd);
				f << fmt;

				std::filesystem::path abs = std::filesystem::absolute(std::filesystem::path(src.path()));
				fmt = std::format("\"file\": \"{}\",\n", abs.c_str());
				f << fmt;

				f << "}";
				if (src != cu->sources().back())
					f << ',';
				f << '\n';
			}
		}
		f << "]\n";
		f.close();
	}

	std::string gen_cmd(std::shared_ptr<Compile> compile_unit) {

		std::string cmd = std::format("{} {} {}/{}", m_compiler.invoke_cmd, m_compiler.name_opt, m_output_dirs.exe, compile_unit->name());
		cmd += std::format(" {}{}", m_compiler.std_opt, compile_unit->getStandard());

		// add sources because fuck
		auto sources = compile_unit->sources();
		for (auto source : sources) {
			cmd += ' ';
			cmd += source.path();
		}

		for (auto dir : compile_unit->include_dirs()) {
			cmd += std::format(" {}{}", m_compiler.inc_dir_opt, dir);
		}

		auto libs = compile_unit->libs();
		for (auto lib : libs) {
			cmd += std::format(" {}{}", m_compiler.lib_opt, lib);
		}
		return cmd;
	}

	constexpr void setOutputdir(const std::string& output_dir, OutputType filetype) {
		switch (filetype) {
		case OutputType::Exe:
			setExeOutputdir(output_dir);
			break;
		default:
			// TODO: Support libs
			break;
		}
	}

	constexpr void setExeOutputdir(const std::string& output_dir) {
		if (output_dir[0] == '/') {
			throw std::invalid_argument("Absolute paths not supported");
		}

		m_output_dirs.exe = output_dir;
	}

	constexpr Compile& addExe(const std::string& name, Language language) {
		if (language != m_compiler.language) {
			throw InvalidLanguage(name);
		}
		m_compile_units.push_back(std::shared_ptr<Compile>(new Compile(name, OutputType::Exe, language)));
		return *m_compile_units.back().get();
	}

private:
	std::vector<std::shared_ptr<Compile>> m_compile_units;
	OutputDirs m_output_dirs;
	std::filesystem::path m_project_path;
	const Compiler m_compiler;
};

}
