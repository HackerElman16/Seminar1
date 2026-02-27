#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <iomanip>

struct LogEntry {
    int id;
    char name[32];
    float value;
    int timestamp;
};

int main() {
    srand(static_cast<unsigned>(time(nullptr)));

    const char* names[] = {
        "Alpha", "Beta", "Gamma", "Delta", "Epsilon",
        "Zeta", "Eta", "Theta", "Iota", "Kappa"
    };

    const char* filename = "journal.bin";

    // Запись 10 структур в бинарный файл
    {
        std::ofstream out(filename, std::ios::binary);
        if (!out) {
            std::cerr << "Ошибка открытия файла для записи!\n";
            return 1;
        }

        for (int i = 0; i < 10; ++i) {
            LogEntry entry;
            entry.id = i + 1;
            entry.value = static_cast<float>(rand() % 10000) / 100.0f;
            entry.timestamp = 1700000000 + rand() % 1000000;
            std::strncpy(entry.name, names[i], sizeof(entry.name) - 1);
            entry.name[sizeof(entry.name) - 1] = '\0';

            out.write(reinterpret_cast<const char*>(&entry), sizeof(LogEntry));
        }

        std::cout << "10 записей успешно записаны в " << filename << "\n\n";
    }

    // Чтение и вывод
    {
        std::ifstream in(filename, std::ios::binary);
        if (!in) {
            std::cerr << "Ошибка открытия файла для чтения!\n";
            return 1;
        }

        std::cout << std::string(60, '=') << "\n";
        std::cout << std::left
            << std::setw(6) << "ID"
            << std::setw(14) << "Имя"
            << std::setw(12) << "Значение"
            << std::setw(14) << "Timestamp"
            << "\n";
        std::cout << std::string(60, '-') << "\n";

        LogEntry entry;
        while (in.read(reinterpret_cast<char*>(&entry), sizeof(LogEntry))) {
            std::cout << std::left
                << std::setw(6) << entry.id
                << std::setw(14) << entry.name
                << std::setw(12) << std::fixed << std::setprecision(2) << entry.value
                << std::setw(14) << entry.timestamp
                << "\n";
        }

        std::cout << std::string(60, '=') << "\n";

        // Размер файла
        in.seekg(0, std::ios::end);
        std::streamsize fileSize = in.tellg();
        std::cout << "\nРазмер файла: " << fileSize << " байт\n";
        std::cout << "(структура: " << sizeof(LogEntry) << " байт × 10 = "
            << sizeof(LogEntry) * 10 << " байт)\n";
    }

    return 0;
}
