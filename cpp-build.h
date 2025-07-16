#include <algorithm>
#include <concepts>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <memory>
#include <string>
#include <sys/stat.h>
#include <system_error>
#include <vector>

namespace CppBuild {

class NoFileOrDirectory : public std::exception {
public:
	NoFileOrDirectory(const std::string& path) {
		std::cout << "CppBuild: No file or directory " << '"' << path << "\"\n";
	}
};

class DuplicateSource : public std::exception {
public:
	DuplicateSource(const std::string& path) {
		std::cout << "CppBuild: Source " << '"' << path << "\" is duplicate\n";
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
		struct stat buf;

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

class Compile {
public:
	Compile() {}
	Compile(const std::string name, OutputType type) : m_name(name), m_type(type) {}

	Compile(const std::string name, OutputType type, const std::vector<Path>& sources) : Compile(name, type) {
		m_sources = sources;
	}

	OutputType type() const {
		return m_type;
	}

	const std::string& name() {
		return m_name;
	};

	void AddSource(const std::string& path) {
		Path source(path);
		for (auto src : m_sources) {
			// TODO: Improve cicle
			if (source.path() == src.path()) {
				throw DuplicateSource(path);
			}
		}
		m_sources.push_back(source);
	}

	const std::vector<Path>& sources() const {
		return m_sources;
	}

protected:
	std::string m_name;
	std::vector<Path> m_sources;
	OutputType m_type;
	// TODO: Add Include dirs
	// TODO: Add lib support
};

class Build {
public:
	// TODO: Add destructor, aka create makefile
	~Build() {
		std::string cmd = "g++ -o "; // TODO: Make it support multiple compilers

		cmd += '"';
		cmd += m_compile_unit->name();
		cmd += "\" ";

		auto sources = m_compile_unit->sources();
		std::string sources_concat = "";
		for (auto source : sources) {
			sources_concat += ' ';
			sources_concat += source.path();
		}

		cmd += sources_concat;

		if (m_compile_unit != NULL) {
			std::cout << cmd;
			if (m_compile_unit->type() == OutputType::Exe) {
				std::cout << "\nCompiling exe\n";
			}
			//std::system(cmd.c_str());
		}
	}

	std::shared_ptr<Compile>& addExe(const std::string& name) {
		m_compile_unit = std::shared_ptr<Compile>(new Compile(name, OutputType::Exe));
		return m_compile_unit;
	}

private:
	std::shared_ptr<Compile> m_compile_unit;
};

}
