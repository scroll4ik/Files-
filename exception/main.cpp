#include <iostream>
#include <iomanip>
#include <string>
#include "Truck.h"
#include "Sedan.h"
#include "Bus.h"
#include "CircularList.h"
#include "SafeInput.h"
#include "Exception.h"
#include "ExceptionInput.h"
#include "ExceptionFile.h"
#include "ExceptionContainer.h"

using namespace std;

void showMenu() {
    cout << "\n====== POLYMORPHIC CIRCULAR LIST MENU ======\n";
    cout << "1. Add Truck\n";
    cout << "2. Add Sedan\n";
    cout << "3. Add Bus\n";
    cout << "4. Display All Transport (Tables by Type)\n";
    cout << "5. Search Transport by Brand (All matches)\n";
    cout << "6. Delete Transport by Index\n";
    cout << "7. Clear Entire List\n";
    cout << "0. Exit\n";
    cout << "===========================================\n";
}

int main() {
    CircularList<Transport*> fleet;
    int choice = -1;

    do {
        showMenu();
        choice = inputInt("Choose action: ", 0, 7);

        try {
            switch (choice) {
            case 1: {
                Truck* t = new Truck();
                cin >> *t;
                fleet.add(t);
                cout << "Truck added to fleet!\n";
                break;
            }
            case 2: {
                Sedan* s = new Sedan();
                cin >> *s;
                fleet.add(s);
                cout << "Sedan added to fleet!\n";
                break;
            }
            case 3: {
                Bus* b = new Bus();
                cin >> *b;
                fleet.add(b);
                cout << "Bus added to fleet!\n";
                break;
            }
            case 4: { // Три таблицы из единого кольца (индексы кольца)
                if (fleet.isEmpty()) {
                    throw ExceptionContainer(ERR_CONT_EMPTY, "Cannot display tables: fleet is empty.");
                }

                // --- 1. ТАБЛИЦА ГРУЗОВИКОВ ---
                bool truckPrinted = false;
                for (int i = 0; i < fleet.getSize(); i++) {
                    Transport* current = fleet.search(i);
                    if (Truck* truck = dynamic_cast<Truck*>(current)) {
                        if (!truckPrinted) {
                            truck->printTableHeader();
                            truckPrinted = true;
                        }
                        cout << left << setw(5) << i << *truck << "\n";
                    }
                }
                if (truckPrinted) {
                    cout << "======================================================================================================\n";
                }

                // --- 2. ТАБЛИЦА СЕДАНОВ ---
                bool sedanPrinted = false;
                for (int i = 0; i < fleet.getSize(); i++) {
                    Transport* current = fleet.search(i);
                    if (Sedan* sedan = dynamic_cast<Sedan*>(current)) {
                        if (!sedanPrinted) {
                            sedan->printTableHeader();
                            sedanPrinted = true;
                        }
                        cout << left << setw(5) << i << *sedan << "\n";
                    }
                }
                if (sedanPrinted) {
                    cout << "======================================================================================================\n";
                }

                // --- 3. ТАБЛИЦА АВТОБУСОВ ---
                bool busPrinted = false;
                for (int i = 0; i < fleet.getSize(); i++) {
                    Transport* current = fleet.search(i);
                    if (Bus* bus = dynamic_cast<Bus*>(current)) {
                        if (!busPrinted) {
                            bus->printTableHeader();
                            busPrinted = true;
                        }
                        cout << left << setw(5) << i << *bus << "\n";
                    }
                }
                if (busPrinted) {
                    cout << "======================================================================================================\n";
                }
                break;
            }
            case 5: { // Поиск по бренду: выводит ВСЕ найденные машины с этим брендом
                if (fleet.isEmpty()) {
                    throw ExceptionContainer(ERR_CONT_EMPTY, "Cannot search: fleet is empty.");
                }

                string targetBrand = inputOnlyLetters("Enter brand to search (letters only): ");
                CircularList<Transport*> results;
                fleet.searchByBrand(targetBrand, results);

                if (results.isEmpty()) {
                    throw ExceptionContainer(ERR_CONT_NOT_FOUND, "No vehicles with such brand found.");
                }

                cout << "\nFound " << results.getSize() << " vehicle(s) with brand '" << targetBrand << "':\n";

                // Вывод всех найденных по таблицам (по типам)
                bool truckPrinted = false;
                for (int i = 0; i < results.getSize(); i++) {
                    Transport* current = results.search(i);
                    if (Truck* truck = dynamic_cast<Truck*>(current)) {
                        if (!truckPrinted) {
                            truck->printTableHeader();
                            truckPrinted = true;
                        }
                        cout << left << setw(5) << (i + 1) << *truck << "\n";
                    }
                }
                if (truckPrinted) {
                    cout << "======================================================================================================\n";
                }

                bool sedanPrinted = false;
                for (int i = 0; i < results.getSize(); i++) {
                    Transport* current = results.search(i);
                    if (Sedan* sedan = dynamic_cast<Sedan*>(current)) {
                        if (!sedanPrinted) {
                            sedan->printTableHeader();
                            sedanPrinted = true;
                        }
                        cout << left << setw(5) << (i + 1) << *sedan << "\n";
                    }
                }
                if (sedanPrinted) {
                    cout << "======================================================================================================\n";
                }

                bool busPrinted = false;
                for (int i = 0; i < results.getSize(); i++) {
                    Transport* current = results.search(i);
                    if (Bus* bus = dynamic_cast<Bus*>(current)) {
                        if (!busPrinted) {
                            bus->printTableHeader();
                            busPrinted = true;
                        }
                        cout << left << setw(5) << (i + 1) << *bus << "\n";
                    }
                }
                if (busPrinted) {
                    cout << "======================================================================================================\n";
                }
                break;
            }
            case 6: { // Удаление по индексу
                if (fleet.isEmpty()) {
                    throw ExceptionContainer(ERR_CONT_EMPTY, "Cannot delete: fleet is empty.");
                }

                int index = inputInt("Enter index to delete (0 to " + to_string(fleet.getSize() - 1) + "): ");
                Transport* toDelete = fleet.search(index);

                cout << "\nDeleting sequence:\n";
                delete toDelete;
                fleet.remove(index);
                cout << "Transport deleted successfully.\n";
                break;
            }
            case 7: { // Полная очистка
                if (fleet.isEmpty()) {
                    throw ExceptionContainer(ERR_CONT_EMPTY, "Fleet is already empty.");
                }

                cout << "\nDeleting sequence for all transport:\n";
                for (int i = 0; i < fleet.getSize(); i++) {
                    delete fleet.search(i);
                }
                fleet.clear();
                cout << "Fleet completely cleared.\n";
                break;
            }
            case 0:
                cout << "Exiting...\n";
                break;
            }
        }
        catch (const ExceptionFile& ex) {
            ex.printError();
        }
        catch (const ExceptionContainer& ex) {
            ex.printError();
        }
        catch (const ExceptionInput& ex) {
            ex.printError();
        }
        catch (const Exception& ex) {
            ex.printError();
        }
        catch (...) {
            cout << "[UNKNOWN ERROR]: Unexpected exception caught!\n";
        }

    } while (choice != 0);

    if (!fleet.isEmpty()) {
        for (int i = 0; i < fleet.getSize(); i++) {
            delete fleet.search(i);
        }
        fleet.clear();
    }

    return 0;
}