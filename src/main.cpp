#include <string>
#include <filesystem>
#include <iostream>

#include "Stack.hpp"
#include "Utils.hpp"

typedef unsigned int ui;

namespace fs = std::filesystem;

int main(int argc, char **argv)
{
	const auto EXECUTABLE_PATH = fs::current_path();
	const auto SOURCE_PATH = fs::current_path().parent_path().parent_path();
	const auto TESTS_PATH = SOURCE_PATH / "tests";
	const auto OUT_PATH = SOURCE_PATH / "out";

	utils::clearDirectory(OUT_PATH);

	if (argc > 3)
		utils::out(utils::PRIVATE_ERRORS::too_many_arguments);

	if (argc == 3)
	{
		const auto pathToFile = std::filesystem::path(argv[1]);
		const auto pathOut = std::filesystem::path(argv[2]);
		utils::stackWork(pathToFile, pathOut, true);
	} // ONE FILE REALIZATION

	if (argc == 1)
	{
		for (const auto &directory : fs::directory_iterator(TESTS_PATH))
		{
			for (const auto &file : fs::directory_iterator(directory))
			{
				const auto [name, extension] = utils::splitBySymbol(file.path().filename().string(), '.');

				if (extension == "in")
				{
					auto outFilePath = OUT_PATH / directory.path().filename() / (name + ".out");
					utils::stackWork(file.path(), outFilePath, true);
				}
			}
		}
	} // TEST MOD

	return 0;
}