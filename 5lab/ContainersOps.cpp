#include "5lab.h"

using namespace std;

namespace Lab5 {

    void AgencySystem::menuSchedulePQ() {
        int ch = -1;
        while (ch != 0) {
            cout << "\n==============================================================\n"
                 << "   2. РАСПИСАНИЕ РЕЙСОВ (priority_queue<Trip>)\n"
                 << "==============================================================\n"
                 << "1. Просмотр ближайших рейсов (или выбор количества)\n"
                 << "2. Сохранить полное расписание в файл (lab5_schedule_report.txt)\n"
                 << "3. Добавить новый рейс (выбор автобуса из автопарка, авто-ID)\n"
                 << "4. Удалить ближайший рейс (pop) или по ID\n"
                 << "5. Редактировать рейс по ID\n"
                 << "6. Поиск рейса (по ID или дате)\n"
                 << "7. Фильтр рейсов (направление / свободные / забитые)\n"
                 << "8. Сортировка и просмотр (поздние / свободные места / цена)\n"
                 << "9. Просмотр и сортировка пассажиров конкретного рейса\n"
                 << "0. Назад в главное меню\n"
                 << "--------------------------------------------------------------\n";
            ch = readInt("Ваш выбор: ", 0, 9);
            if (cin.eof()) return;

            if (ch == 1) {
                if (schedulePQ.empty()) { cout << "Расписание пусто.\n"; continue; }
                cout << "1. Показать ближайшие 12 рейсов\n"
                     << "2. Показать все рейсы (" << schedulePQ.size() << " шт.)\n"
                     << "0. Назад\n";
                int m = readInt("Выбор (0-2): ", 0, 2);
                if (m == 0) continue;
                cout << "\nБлижайший рейс (top): №" << schedulePQ.top().getTripId()
                     << " | " << schedulePQ.top().getDateTimeStr()
                     << " | " << schedulePQ.top().getDirection() << "\n";
                printTrips(cout, m == 1 ? 12 : 0);
            } else if (ch == 2) {
                ofstream fout("lab5_schedule_report.txt");
                fout << "РАСПИСАНИЕ РЕЙСОВ МИНСК <-> ВИТЕБСК (всего: " << schedulePQ.size() << ")\n";
                printTrips(fout, 0);
                cout << "Расписание сохранено в файл lab5_schedule_report.txt!\n";
            } else if (ch == 3) {
                Bus chosenBus;
                if (!chooseBusFromPark(chosenBus)) continue;

                string dateStr;
                if (!readStrOrBack("Дата рейса (ДД.ММ.ГГГГ, 0 - отмена): ", dateStr)) continue;
                int h = readInt("Час отправления (0-23): ", 0, 23);
                int m = readInt("Минуты (0-59): ", 0, 59);
                cout << "Направление:\n1. Минск -> Витебск\n2. Витебск -> Минск\n0. Отмена\n";
                int dirChoice = readInt("Выбор (0-2): ", 0, 2);
                if (dirChoice == 0) continue;
                string dir = (dirChoice == 1) ? "Минск -> Витебск" : "Витебск -> Минск";
                float price = readFloat("Цена билета (BYN): ", 1.0f, 500.0f);

                int newId = nextTripId++;
                schedulePQ.push(Trip(newId, dateStr, makeDateKey(dateStr), h, m, dir,
                    chosenBus.getModel(), chosenBus.getPlateNumber(), chosenBus.getCapacity(), price));
                cout << "Рейс №" << newId << " (" << dir << ", " << dateStr << " " << formatTime(h, m)
                     << ", автобус " << chosenBus.getPlateNumber() << ") добавлен!\n";
            } else if (ch == 4) {
                if (schedulePQ.empty()) { cout << "Расписание пусто.\n"; continue; }
                cout << "1. Удалить ближайший рейс (pop)\n"
                     << "2. Удалить рейс по ID\n"
                     << "0. Назад\n";
                int m = readInt("Выберите способ (0-2): ", 0, 2);
                if (m == 0) continue;
                if (m == 1) {
                    cout << "Удален ближайший рейс №" << schedulePQ.top().getTripId() << "\n";
                    schedulePQ.pop();
                } else {
                    int id = readInt("Введите ID рейса (0 - отмена): ", 0, 999999);
                    if (id == 0) continue;
                    vector<Trip> v = pqToVec(schedulePQ);
                    bool ok = false;
                    for (int i = 0; i < (int)v.size(); i++) {
                        if (v[i].getTripId() == id) { v.erase(v.begin() + i); ok = true; break; }
                    }
                    schedulePQ = vecToPq(v);
                    cout << (ok ? "Рейс удален из расписания!\n" : "Рейс не найден.\n");
                }
            } else if (ch == 5) {
                int id = readInt("Введите ID рейса для редактирования (0 - назад): ", 0, 999999);
                if (id == 0) continue;
                Trip tr;
                if (!findTripById(id, tr)) { cout << "Рейс не найден!\n"; continue; }
                cout << "Текущие данные:\n";
                printTripHeader(cout); cout << tr << "\n" << TRIP_BORDER << "\n";

                string dateStr;
                if (!readStrOrBack("Новая дата (ДД.ММ.ГГГГ, 0 - отмена): ", dateStr)) continue;
                int h = readInt("Новый час (0-23): ", 0, 23);
                int m = readInt("Новые минуты (0-59): ", 0, 59);
                cout << "Направление:\n1. Минск -> Витебск\n2. Витебск -> Минск\n0. Отмена\n";
                int dirC = readInt("Выбор (0-2): ", 0, 2);
                if (dirC == 0) continue;

                Bus chosenBus;
                if (!chooseBusFromPark(chosenBus)) continue;
                if (chosenBus.getCapacity() < tr.getBookedCount()) {
                    cout << "Ошибка: вместимость автобуса (" << chosenBus.getCapacity()
                         << ") меньше числа уже записанных пассажиров (" << tr.getBookedCount() << ")!\n";
                    continue;
                }
                float price = readFloat("Цена билета (BYN): ", 1.0f, 500.0f);

                tr.setDate(dateStr);
                tr.setDepTime(h, m);
                tr.setDirection(dirC == 1 ? "Минск -> Витебск" : "Витебск -> Минск");
                tr.setBusModel(chosenBus.getModel());
                tr.setBusPlate(chosenBus.getPlateNumber());
                tr.setCapacity(chosenBus.getCapacity());
                tr.setPrice(price);
                updateTripInPQ(tr);
                cout << "Рейс №" << id << " обновлен!\n";
            } else if (ch == 6) {
                cout << "1. Поиск по ID рейса\n2. Поиск по дате (ДД.ММ.ГГГГ)\n0. Назад\n";
                int m = readInt("Выберите способ (0-2): ", 0, 2);
                if (m == 0) continue;
                int sId = (m == 1) ? readInt("ID рейса (0 - назад): ", 0, 999999) : 0;
                if (m == 1 && sId == 0) continue;
                string sDate;
                if (m == 2 && !readStrOrBack("Дата (ДД.ММ.ГГГГ, 0 - назад): ", sDate)) continue;
                vector<Trip> v = pqToVec(schedulePQ);
                bool found = false;
                for (int i = 0; i < (int)v.size(); i++) {
                    bool hit = (m == 1) ? (v[i].getTripId() == sId) : (v[i].getDate() == sDate);
                    if (hit) { if (!found) printTripHeader(cout); cout << v[i] << "\n"; found = true; }
                }
                cout << (found ? TRIP_BORDER + "\n" : "Рейсы не найдены.\n");
            } else if (ch == 7) {
                cout << "1. Только Минск -> Витебск\n"
                     << "2. Только Витебск -> Минск\n"
                     << "3. Только рейсы со свободными местами\n"
                     << "4. Только полностью заполненные рейсы\n"
                     << "0. Назад\n";
                int m = readInt("Выберите фильтр (0-4): ", 0, 4);
                if (m == 0) continue;
                vector<Trip> v = pqToVec(schedulePQ);
                bool found = false;
                for (int i = 0; i < (int)v.size(); i++) {
                    bool hit = false;
                    if (m == 1) hit = (v[i].getDirection() == "Минск -> Витебск");
                    else if (m == 2) hit = (v[i].getDirection() == "Витебск -> Минск");
                    else if (m == 3) hit = !v[i].isFull();
                    else hit = v[i].isFull();
                    if (hit) { if (!found) printTripHeader(cout); cout << v[i] << "\n"; found = true; }
                }
                cout << (found ? TRIP_BORDER + "\n" : "Подходящих рейсов не найдено.\n");
            } else if (ch == 8) {
                if (schedulePQ.empty()) { cout << "Расписание пусто.\n"; continue; }
                cout << "1. От поздних рейсов к ранним (greater<Trip>)\n"
                     << "2. По количеству свободных мест (по убыванию)\n"
                     << "3. По цене билета (по возрастанию)\n"
                     << "0. Назад\n";
                int m = readInt("Выберите порядок (0-3): ", 0, 3);
                if (m == 0) continue;
                if (m == 1) {
                    priority_queue<Trip> copy = schedulePQ;
                    priority_queue<Trip, vector<Trip>, greater<Trip>> pqLate;
                    while (!copy.empty()) { pqLate.push(copy.top()); copy.pop(); }
                    printTripHeader(cout);
                    int shown = 0;
                    while (!pqLate.empty() && shown < 16) {
                        cout << pqLate.top() << "\n"; pqLate.pop(); shown++;
                    }
                    cout << TRIP_BORDER << "\n";
                } else {
                    vector<Trip> v = pqToVec(schedulePQ);
                    for (int i = 0; i < (int)v.size(); i++) {
                        for (int j = i + 1; j < (int)v.size(); j++) {
                            bool sw = (m == 2) ? (v[j].getFreeSeats() > v[i].getFreeSeats()) : (v[j].getPrice() < v[i].getPrice());
                            if (sw) { Trip tmp = v[i]; v[i] = v[j]; v[j] = tmp; }
                        }
                    }
                    printTripHeader(cout);
                    for (int i = 0; i < (int)v.size() && i < 16; i++) cout << v[i] << "\n";
                    cout << TRIP_BORDER << "\n";
                }
            } else if (ch == 9) {
                printTrips(cout, 12);
                int id = readInt("Введите ID рейса (0 - назад): ", 0, 999999);
                if (id != 0) manageTripPassengers(id);
            }
            saveToFiles();
        }
    }

    void AgencySystem::menuWaitlistQueue() {
        int ch = -1;
        while (ch != 0) {
            cout << "\n==============================================================\n"
                 << "   3. ЛИСТ ОЖИДАНИЯ НА ЗАБИТЫЕ РЕЙСЫ (queue<WaitlistEntry>)\n"
                 << "==============================================================\n"
                 << "1. Просмотр очереди ожидания на экране\n"
                 << "2. Сохранить очередь ожидания в файл (lab5_waitlist_report.txt)\n"
                 << "3. Поставить клиента в очередь на заполненный рейс (push)\n"
                 << "4. Удалить первого из очереди (pop) или по ID заявки\n"
                 << "5. Редактировать данные клиента в очереди по ID\n"
                 << "6. Поиск в очереди (по ID, телефону или ФИО)\n"
                 << "7. Фильтр очереди (по ID рейса или направлению)\n"
                 << "8. Сортировка очереди (по ФИО или ID рейса)\n"
                 << "0. Назад в главное меню\n"
                 << "--------------------------------------------------------------\n";
            ch = readInt("Ваш выбор: ", 0, 8);
            if (cin.eof()) return;

            if (ch == 1) {
                cout << "\nВсего клиентов в листе ожидания (size): " << waitQueue.size() << "\n";
                if (!waitQueue.empty()) {
                    cout << "Первый на освободившееся место (front): " << waitQueue.front().getClientName()
                         << " (рейс №" << waitQueue.front().getTripId() << ")\n";
                    cout << "Последний в очереди (back):             " << waitQueue.back().getClientName()
                         << " (рейс №" << waitQueue.back().getTripId() << ")\n";
                }
                printWaitlist(cout);
            } else if (ch == 2) {
                ofstream fout("lab5_waitlist_report.txt");
                fout << "ЛИСТ ОЖИДАНИЯ НА ПЕРЕПОЛНЕННЫЕ РЕЙСЫ (queue<WaitlistEntry>)\n";
                printWaitlist(fout);
                cout << "Лист ожидания сохранен в файл lab5_waitlist_report.txt!\n";
            } else if (ch == 3) {
                cout << "Заполненные рейсы, на которые можно встать в очередь:\n";
                vector<Trip> v = pqToVec(schedulePQ);
                bool anyFull = false;
                for (int i = 0; i < (int)v.size(); i++) {
                    if (v[i].isFull()) {
                        if (!anyFull) printTripHeader(cout);
                        cout << v[i] << "\n";
                        anyFull = true;
                    }
                }
                if (!anyFull) {
                    cout << "Сейчас нет полностью заполненных рейсов (можно сразу заказать место!).\n";
                    continue;
                }
                cout << TRIP_BORDER << "\n";
                int tId = readInt("Введите ID заполненного рейса (0 - назад): ", 0, 999999);
                if (tId == 0) continue;
                Trip tr;
                if (!findTripById(tId, tr)) { cout << "Рейс не найден!\n"; continue; }
                if (!tr.isFull()) { cout << "На этом рейсе есть свободные места, оформите обычный заказ!\n"; continue; }

                string name, phone, pass;
                if (!readStrOrBack("ФИО клиента (0 - отмена): ", name)) continue;
                if (!readStrOrBack("Телефон (0 - отмена): ", phone)) continue;
                if (!readStrOrBack("Паспорт (0 - отмена): ", pass)) continue;
                int id = nextWaitId++;
                waitQueue.push(WaitlistEntry(id, tId, tr.getDirection(), tr.getDateTimeStr(), name, phone, pass));
                cout << "Клиент поставлен в лист ожидания под №" << id << "!\n";
            } else if (ch == 4) {
                if (waitQueue.empty()) { cout << "Очередь ожидания пуста.\n"; continue; }
                cout << "1. Удалить первого из очереди (pop)\n2. Удалить по ID заявки\n0. Назад\n";
                int m = readInt("Выберите способ (0-2): ", 0, 2);
                if (m == 0) continue;
                if (m == 1) {
                    cout << "Удален клиент: " << waitQueue.front().getClientName() << "\n";
                    waitQueue.pop();
                } else {
                    int id = readInt("ID заявки ожидания (0 - отмена): ", 0, 999999);
                    if (id == 0) continue;
                    vector<WaitlistEntry> v = queueToVec(waitQueue);
                    bool ok = false;
                    for (int i = 0; i < (int)v.size(); i++) {
                        if (v[i].getWaitId() == id) { v.erase(v.begin() + i); ok = true; break; }
                    }
                    waitQueue = vecToQueue(v);
                    cout << (ok ? "Запись удалена!\n" : "Запись не найдена.\n");
                }
            } else if (ch == 5) {
                if (waitQueue.empty()) { cout << "Очередь ожидания пуста.\n"; continue; }
                int id = readInt("Введите ID заявки ожидания (0 - назад): ", 0, 999999);
                if (id == 0) continue;
                vector<WaitlistEntry> v = queueToVec(waitQueue);
                bool ok = false;
                for (int i = 0; i < (int)v.size(); i++) {
                    if (v[i].getWaitId() == id) {
                        string n, ph, ps;
                        if (!readStrOrBack("Новое ФИО (0 - отмена): ", n)) break;
                        if (!readStrOrBack("Новый телефон (0 - отмена): ", ph)) break;
                        if (!readStrOrBack("Новый паспорт (0 - отмена): ", ps)) break;
                        v[i].setClientName(n);
                        v[i].setPhone(ph);
                        v[i].setPassport(ps);
                        ok = true;
                        break;
                    }
                }
                waitQueue = vecToQueue(v);
                if (ok) cout << "Запись обновлена!\n";
            } else if (ch == 6) {
                if (waitQueue.empty()) { cout << "Очередь ожидания пуста.\n"; continue; }
                cout << "1. По ID заявки\n2. По телефону\n3. По ФИО\n0. Назад\n";
                int m = readInt("Выберите способ (0-3): ", 0, 3);
                if (m == 0) continue;
                int sId = (m == 1) ? readInt("ID заявки (0 - назад): ", 0, 999999) : 0;
                if (m == 1 && sId == 0) continue;
                string q;
                if (m != 1 && !readStrOrBack("Строка поиска (0 - назад): ", q)) continue;
                vector<WaitlistEntry> v = queueToVec(waitQueue);
                bool found = false;
                for (int i = 0; i < (int)v.size(); i++) {
                    bool hit = (m == 1) ? (v[i].getWaitId() == sId)
                             : (m == 2) ? (v[i].getPhone() == q)
                                        : (v[i].getClientName().find(q) != string::npos);
                    if (hit) { if (!found) printWaitHeader(cout); cout << v[i] << "\n"; found = true; }
                }
                cout << (found ? WAIT_BORDER + "\n" : "Совпадений не найдено.\n");
            } else if (ch == 7) {
                if (waitQueue.empty()) { cout << "Очередь ожидания пуста.\n"; continue; }
                cout << "1. По ID рейса\n2. По направлению\n0. Назад\n";
                int m = readInt("Выберите фильтр (0-2): ", 0, 2);
                if (m == 0) continue;
                int tId = (m == 1) ? readInt("ID рейса (0 - назад): ", 0, 999999) : 0;
                if (m == 1 && tId == 0) continue;
                string dir;
                if (m == 2) {
                    int dc = readInt("1. Минск -> Витебск  2. Витебск -> Минск  0. Назад: ", 0, 2);
                    if (dc == 0) continue;
                    dir = (dc == 1) ? "Минск -> Витебск" : "Витебск -> Минск";
                }
                vector<WaitlistEntry> v = queueToVec(waitQueue);
                bool found = false;
                for (int i = 0; i < (int)v.size(); i++) {
                    bool hit = (m == 1) ? (v[i].getTripId() == tId) : (v[i].getDirection() == dir);
                    if (hit) { if (!found) printWaitHeader(cout); cout << v[i] << "\n"; found = true; }
                }
                cout << (found ? WAIT_BORDER + "\n" : "Подходящих записей нет.\n");
            } else if (ch == 8) {
                if (waitQueue.size() < 2) { cout << "Недостаточно записей для сортировки.\n"; continue; }
                cout << "1. По ФИО (А -> Я)\n2. По ФИО (Я -> А)\n3. По ID рейса (возрастание)\n0. Назад\n";
                int m = readInt("Выберите порядок (0-3): ", 0, 3);
                if (m == 0) continue;
                if (m == 1) {
                    priority_queue<WaitlistEntry, vector<WaitlistEntry>, greater<WaitlistEntry>> pq;
                    while (!waitQueue.empty()) { pq.push(waitQueue.front()); waitQueue.pop(); }
                    while (!pq.empty()) { waitQueue.push(pq.top()); pq.pop(); }
                } else if (m == 2) {
                    priority_queue<WaitlistEntry> pq;
                    while (!waitQueue.empty()) { pq.push(waitQueue.front()); waitQueue.pop(); }
                    while (!pq.empty()) { waitQueue.push(pq.top()); pq.pop(); }
                } else {
                    vector<WaitlistEntry> v = queueToVec(waitQueue);
                    for (int i = 0; i < (int)v.size(); i++) {
                        for (int j = i + 1; j < (int)v.size(); j++) {
                            if (v[j].getTripId() < v[i].getTripId()) {
                                WaitlistEntry tmp = v[i]; v[i] = v[j]; v[j] = tmp;
                            }
                        }
                    }
                    waitQueue = vecToQueue(v);
                }
                cout << "Очередь ожидания отсортирована!\n";
                printWaitlist(cout);
            }
            saveToFiles();
        }
    }

    void AgencySystem::menuOperationsStack() {
        int ch = -1;
        while (ch != 0) {
            cout << "\n==============================================================\n"
                 << "   4. ЖУРНАЛ ОПЕРАЦИЙ: ЗАКАЗЫ И ОТКАЗЫ (stack<Operation>)\n"
                 << "==============================================================\n"
                 << "1. Просмотр журнала операций (от последней top() к ранним)\n"
                 << "2. Сохранить отчет операций в файл (lab5_operations_report.txt)\n"
                 << "3. Добавить запись операции вручную (push)\n"
                 << "4. Удалить последнюю операцию (pop) или по ID операции\n"
                 << "5. Редактировать запись операции по ID\n"
                 << "6. Поиск операции (по ID, ФИО клиента или ID рейса)\n"
                 << "7. Фильтр операций (только Заказ / только Отказ / по рейсу)\n"
                 << "8. Сортировка журнала (по сумме или ID операции)\n"
                 << "0. Назад в главное меню\n"
                 << "--------------------------------------------------------------\n";
            ch = readInt("Ваш выбор: ", 0, 8);
            if (cin.eof()) return;

            if (ch == 1) {
                cout << "\nВсего операций в стеке (size): " << opStack.size() << "\n";
                if (!opStack.empty()) {
                    cout << "Последняя операция (top): №" << opStack.top().getOpId()
                         << " [" << opStack.top().getOpType() << "] "
                         << opStack.top().getClientName() << " (рейс №" << opStack.top().getTripId() << ")\n";
                }
                printOperations(cout);
            } else if (ch == 2) {
                ofstream fout("lab5_operations_report.txt");
                fout << "ЖУРНАЛ ПРОВЕДЕННЫХ ОПЕРАЦИЙ (stack<Operation>)\n";
                printOperations(fout);
                cout << "Журнал операций сохранен в файл lab5_operations_report.txt!\n";
            } else if (ch == 3) {
                cout << "Тип операции:\n1. Заказ\n2. Отказ\n0. Назад\n";
                int tC = readInt("Выбор (0-2): ", 0, 2);
                if (tC == 0) continue;
                string typeStr = (tC == 1) ? "Заказ" : "Отказ";
                int tId = readInt("ID рейса (0 - отмена): ", 0, 999999);
                if (tId == 0) continue;
                Trip tr;
                string dir = "Минск -> Витебск";
                string dt = currentDateStr() + " 08:00";
                if (findTripById(tId, tr)) { dir = tr.getDirection(); dt = tr.getDateTimeStr(); }
                string name, phone;
                if (!readStrOrBack("ФИО клиента (0 - отмена): ", name)) continue;
                if (!readStrOrBack("Телефон (0 - отмена): ", phone)) continue;
                int seat = readInt("Номер места: ", 1, 60);
                float amt = readFloat("Сумма (BYN): ", 0.0f, 500.0f);
                int id = nextOpId++;
                opStack.push(Operation(id, typeStr, tId, dir, dt, name, phone, seat, amt, currentDateStr()));
                cout << "Операция №" << id << " добавлена на вершину стека!\n";
            } else if (ch == 4) {
                if (opStack.empty()) { cout << "Журнал операций пуст.\n"; continue; }
                cout << "1. Удалить последнюю операцию (pop)\n2. Удалить операцию по ID\n0. Назад\n";
                int m = readInt("Выберите способ (0-2): ", 0, 2);
                if (m == 0) continue;
                if (m == 1) {
                    cout << "Удалена операция №" << opStack.top().getOpId() << "\n";
                    opStack.pop();
                } else {
                    int id = readInt("ID операции (0 - отмена): ", 0, 999999);
                    if (id == 0) continue;
                    vector<Operation> v = stackToVec(opStack);
                    bool ok = false;
                    for (int i = 0; i < (int)v.size(); i++) {
                        if (v[i].getOpId() == id) { v.erase(v.begin() + i); ok = true; break; }
                    }
                    opStack = vecToStack(v);
                    cout << (ok ? "Операция удалена!\n" : "Операция не найдена.\n");
                }
            } else if (ch == 5) {
                if (opStack.empty()) { cout << "Журнал операций пуст.\n"; continue; }
                int id = readInt("ID операции для редактирования (0 - назад): ", 0, 999999);
                if (id == 0) continue;
                vector<Operation> v = stackToVec(opStack);
                bool ok = false;
                for (int i = 0; i < (int)v.size(); i++) {
                    if (v[i].getOpId() == id) {
                        string n, ph;
                        if (!readStrOrBack("Новое ФИО клиента (0 - отмена): ", n)) break;
                        if (!readStrOrBack("Новый телефон (0 - отмена): ", ph)) break;
                        v[i].setClientName(n);
                        v[i].setPhone(ph);
                        v[i].setAmount(readFloat("Новая сумма (BYN): ", 0.0f, 500.0f));
                        ok = true;
                        break;
                    }
                }
                opStack = vecToStack(v);
                if (ok) cout << "Операция обновлена!\n";
            } else if (ch == 6) {
                if (opStack.empty()) { cout << "Журнал операций пуст.\n"; continue; }
                cout << "1. По ID операции\n2. По ФИО клиента\n3. По ID рейса\n0. Назад\n";
                int m = readInt("Выберите способ (0-3): ", 0, 3);
                if (m == 0) continue;
                int sNum = (m == 1 || m == 3) ? readInt("Введите ID (0 - назад): ", 0, 999999) : 0;
                if ((m == 1 || m == 3) && sNum == 0) continue;
                string q;
                if (m == 2 && !readStrOrBack("ФИО или часть ФИО (0 - назад): ", q)) continue;
                vector<Operation> v = stackToVec(opStack);
                bool found = false;
                for (int i = 0; i < (int)v.size(); i++) {
                    bool hit = (m == 1) ? (v[i].getOpId() == sNum)
                             : (m == 3) ? (v[i].getTripId() == sNum)
                                        : (v[i].getClientName().find(q) != string::npos);
                    if (hit) { if (!found) printOpHeader(cout); cout << v[i] << "\n"; found = true; }
                }
                cout << (found ? OP_BORDER + "\n" : "Операции не найдены.\n");
            } else if (ch == 7) {
                if (opStack.empty()) { cout << "Журнал операций пуст.\n"; continue; }
                cout << "1. Только заказы\n2. Только отказы\n3. По ID рейса\n0. Назад\n";
                int m = readInt("Выберите фильтр (0-3): ", 0, 3);
                if (m == 0) continue;
                int tId = (m == 3) ? readInt("ID рейса (0 - назад): ", 0, 999999) : 0;
                if (m == 3 && tId == 0) continue;
                vector<Operation> v = stackToVec(opStack);
                bool found = false;
                for (int i = 0; i < (int)v.size(); i++) {
                    bool hit = (m == 1) ? (v[i].getOpType() == "Заказ" || v[i].getOpType() == "Из очереди")
                             : (m == 2) ? (v[i].getOpType() == "Отказ")
                                        : (v[i].getTripId() == tId);
                    if (hit) { if (!found) printOpHeader(cout); cout << v[i] << "\n"; found = true; }
                }
                cout << (found ? OP_BORDER + "\n" : "Подходящих операций не найдено.\n");
            } else if (ch == 8) {
                if (opStack.size() < 2) { cout << "Недостаточно операций для сортировки.\n"; continue; }
                cout << "1. По сумме (возрастание)\n2. По сумме (убывание)\n3. По ID операции (от свежих к старым)\n0. Назад\n";
                int m = readInt("Выберите порядок (0-3): ", 0, 3);
                if (m == 0) continue;
                if (m == 1) {
                    priority_queue<Operation> pq;
                    while (!opStack.empty()) { pq.push(opStack.top()); opStack.pop(); }
                    while (!pq.empty()) { opStack.push(pq.top()); pq.pop(); }
                } else if (m == 2) {
                    priority_queue<Operation, vector<Operation>, greater<Operation>> pq;
                    while (!opStack.empty()) { pq.push(opStack.top()); opStack.pop(); }
                    while (!pq.empty()) { opStack.push(pq.top()); pq.pop(); }
                } else {
                    vector<Operation> v = stackToVec(opStack);
                    for (int i = 0; i < (int)v.size(); i++) {
                        for (int j = i + 1; j < (int)v.size(); j++) {
                            if (v[j].getOpId() > v[i].getOpId()) {
                                Operation tmp = v[i]; v[i] = v[j]; v[j] = tmp;
                            }
                        }
                    }
                    opStack = vecToStack(v);
                }
                cout << "Журнал операций отсортирован!\n";
                printOperations(cout);
            }
            saveToFiles();
        }
    }

}
