#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

std::vector<std::string> split(const std::string& s, char delimiter) {
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream tokenStream(s);
    while (std::getline(tokenStream, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

int main(int argc, char* argv[]) {
    std::string input_file = (argc > 1) ? argv[1] : "input.csv";
    std::string output_file = (argc > 2) ? argv[2] : "output.json";

    std::ifstream file(input_file);
    if (!file.is_open()) {
        std::cerr << "Ошибка: не удалось открыть " << input_file << "\n";
        return 1;
    }

    std::string line;
    std::vector<std::string> headers;
    bool first = true;
    std::ofstream out(output_file);
    out << "[\n";

    bool has_data = false;
    while (std::getline(file, line)) {
        auto values = split(line, ',');
        if (first) {
            headers = values;
            first = false;
            continue;
        }
        if (!has_data) has_data = true;
        else out << ",\n";
        out << "  {\n";
        for (size_t i = 0; i < values.size() && i < headers.size(); ++i) {
            out << "    \"" << headers[i] << "\": \"" << values[i] << "\"";
            if (i < values.size() - 1 && i < headers.size() - 1) out << ",";
            out << "\n";
        }
        out << "  }";
    }
    out << "\n]";
    file.close();
    out.close();

    std::cout << "Конвертация завершена: " << output_file << "\n";
    return 0;
}
