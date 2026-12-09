#include <iostream>
#include <hidapi/hidapi.h>
#include <unistd.h>
#include <iomanip> // Для std::hex

// Таблица соответствия HID Usage ID -> символ (базовая раскладка US)
char hid_key_to_char(int usage) {
    // Буквы a-z
    if (usage >= 0x04 && usage <= 0x1D) {
        return 'a' + (usage - 0x04);
    }
    // Цифры 1-9, 0
    if (usage >= 0x1E && usage <= 0x26) {
        return '1' + (usage - 0x1E);
    }
    if (usage == 0x27) return '0';
    
    // Пробел
    if (usage == 0x2C) return ' ';
    // Enter
    if (usage == 0x28) return '\n';
    // Escape
    if (usage == 0x29) return 27; // ESC
    
    return '?'; // Неизвестная клавиша
}

int main() {
    if (hid_init()) {
        std::cerr << "Ошибка инициализации hidapi" << std::endl;
        return 1;
    }

    // ВАЖНО: Замените 0x1234 и 0x5678 на реальные VID и PID вашей клавиатуры!
    hid_device *handle = hid_open(0x1234, 0x5678, nullptr);
    if (!handle) {
        std::cerr << "Не удалось открыть устройство" << std::endl;
        hid_exit();
        return 1;
    }

    std::cout << "Устройство успешно открыто. Нажимайте клавиши (Ctrl+C для выхода)..." << std::endl;

    unsigned char report[9]; // 8 байт данных + 1 байт отчета (Report ID)
    
    while (true) {
        int res = hid_read(handle, report, sizeof(report));
        
        if (res > 0) {
            // report[0] - Report ID (обычно 0)
            // report[1] - модификаторы (битовые маски: Shift, Ctrl, Alt)
            // report[2] - зарезервирован
            // report[3..8] - коды до 6 клавиш
            
            // Выводим модификаторы только если они нажаты
            if (report[1] != 0) {
                std::cout << "Модификаторы: 0x" << std::hex << (int)report[1] << std::dec << std::endl;
            }

            for (int i = 3; i < 9; ++i) {
                if (report[i] != 0) {
                    std::cout << "Клавиша: " << hid_key_to_char(report[i]) 
                              << " (код: 0x" << std::hex << (int)report[i] << std::dec << ")" << std::endl;
                }
            }
        }
        usleep(10000); // 10 мс
    }

    hid_close(handle);
    hid_exit();
    return 0;
}