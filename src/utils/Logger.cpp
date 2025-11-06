#include "utils/Logger.hpp"
#include <iostream>

void Logger::log(const std::string& mensaje, Nivel nivel) {
    switch (nivel) {
        case INFO:
            std::cout << "[INFO] " << mensaje << std::endl;
            break;
        case ADVERTENCIA:
            std::cout << "[WARN] " << mensaje << std::endl;
            break;
        case ERROR:
            std::cerr << "[ERROR] " << mensaje << std::endl;
            break;
    }
}
