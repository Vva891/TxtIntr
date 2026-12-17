#include <iostream>
#include <string>
#include <cmath>
#include <getopt.h>

void printHelp(const char* progName) {
    std::cout << "тригонометрический калькулятор\n"
              << "Использование: " << progName << " -o <atan|acot> [-m <rad|deg>] <операнд>\n"
              << "  -o, --operation <op>   atan (arctg) или acot (arcctg)\n"
              << "  -m, --mode <mode>      rad (радианы) или deg (градусы)\n"
              << "  -h, --help             показать справку\n";
}

int main(int argc, char* argv[]) {
    if (argc == 1) { printHelp(argv[0]); return 0; }
    std::string operation, mode = "rad";
    const option long_opts[] = {
        {"operation", required_argument, nullptr, 'o'},
        {"mode",      required_argument, nullptr, 'm'},
        {"help",      no_argument,       nullptr, 'h'},
        {nullptr,     0,                 nullptr,  0 }
    };
    int opt;
    while ((opt = getopt_long(argc, argv, "o:m:h", long_opts, nullptr)) != -1) {
        if (opt == 'o') operation = optarg;
        else if (opt == 'm') mode = optarg;
        else if (opt == 'h') { printHelp(argv[0]); return 0; }
        else { std::cerr << " неизвестный параметр\n"; return 1; }
    }
    if (operation != "atan" && operation != "acot") {
        std::cerr << "неверная операция (-o atan или -o acot)\n"; return 1;
    }
    if (mode != "rad" && mode != "deg") {
        std::cerr << " неверный режим "; return 1;
    }
    if (argc - optind != 1) {
        std::cerr << " требуется ровно 1 операнд\n"; return 1;
    }
    double x = 0.0;
    try {
        size_t pos = 0;
        std::string s = argv[optind];
        x = std::stod(s, &pos);
        if (pos != s.length()) throw std::invalid_argument("");
    } catch (...) {
        std::cerr << "Ошибка: некорректное число\n"; return 1;
    }
    double res = (operation == "atan") ? std::atan(x) : (M_PI_2 - std::atan(x));
    if (mode == "deg") res *= (180.0 / M_PI);
    std::cout << res << "\n";
    return 0;
}
