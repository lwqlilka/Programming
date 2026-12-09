
#include <iostream>
#include <iomanip>
#include <hidapi/hidapi.h>

using namespace std;

int main() {

    if (hid_init() != 0) {
        cerr << "Ошибка инициализации HIDAPI" << endl;
        return 1;
    }

    // Получаем список доступных HID-устройств
    hid_device_info* devices = hid_enumerate(0, 0);

    if (devices == nullptr) {
        cout << "HID-устройства не найдены" << endl;
    }
    else {
        cout << "Найденные HID-устройства:\n";

        for (hid_device_info* device = devices;
             device != nullptr;
             device = device->next) {

            cout << "VID: 0x"
                 << hex << device->vendor_id;

            cout << " PID: 0x"
                 << device->product_id << dec << endl;

            cout << "Интерфейс: "
                 << device->interface_number << endl;

            cout << "----------------------\n";
        }
    }

    // Освобождаем память
    hid_free_enumeration(devices);

    // Завершаем работу библиотеки
    hid_exit();

    return 0;
}
