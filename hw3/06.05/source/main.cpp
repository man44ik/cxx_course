#include <boost/dll.hpp>

#include <exception>
#include <filesystem>
#include <iostream>
#include <print>
#include <string>

int main(int, char ** argv)
{
    std::filesystem::path const executable_dir =
        std::filesystem::absolute(argv[0]).parent_path();

    std::print("Available libraries: libversion_v1.so, libversion_v2.so\n");

    std::string path;

    while (true)
    {
        std::print("Enter shared library file name or 'exit':\n");

        if (!(std::cin >> path) || path == "exit")
        {
            break;
        }

        if (path.find('/') == std::string::npos)
        {
            auto const candidate = executable_dir / path;

            path = std::filesystem::exists(candidate) ? candidate.string() : "./" + path;
        }

        try
        {
            auto test = boost::dll::import_symbol < void() > (path, "test");

            test();
        }
        catch (std::exception const & exception)
        {
            std::cerr << "error: " << exception.what() << '\n';
        }
    }
}
