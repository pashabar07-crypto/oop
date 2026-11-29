#include "6lab.h"

using namespace std;

namespace Lab6 {

    const string VEH_BORDER = "+------+----------------+--------------------+-------------+-------+";
    const string RTE_BORDER = "+------+----------------+------------+------------+-------+--------+";
    const string TRP_BORDER = "+------+---------------+-------------------+------------+-------+-------------+--------+--------+--------------+";
    const string TKT_BORDER = "+------+-------+-----------+-------------------+-------------------+--------+--------------------+";
    const string DSP_BORDER = "+------+-------+------------------+-----------+-----+------+------------------+----------------------+";
    const string RPT_BORDER = "+-------+-------------------+------------------+-------------+--------+--------+----------+";

    Vehicle* TransportSystemApp::findVehicleById(int id) const {
        for (int i = 0; i < (int)vehicles.size(); i++) {
            if (vehicles[i]->getId() == id) return vehicles[i];
        }
        return nullptr;
    }

    RouteBase* TransportSystemApp::findRouteById(int id) const {
        for (int i = 0; i < (int)routes.size(); i++) {
            if (routes[i]->getId() == id) return routes[i];
        }
        return nullptr;
    }

    Trip* TransportSystemApp::findTripById(int id) const {
        for (int i = 0; i < (int)trips.size(); i++) {
            if (trips[i]->getId() == id) return trips[i];
        }
        return nullptr;
    }

    int TransportSystemApp::countTripTickets(int tripId) const {
        int count = 0;
        for (int i = 0; i < (int)tickets.size(); i++) {
            if (tickets[i]->getTripId() == tripId) count++;
        }
        return count;
    }

    float TransportSystemApp::calcTripRevenue(int tripId) const {
        float sum = 0.0f;
        for (int i = 0; i < (int)tickets.size(); i++) {
            if (tickets[i]->getTripId() == tripId) sum += tickets[i]->getFinalPrice();
        }
        return sum;
    }

    bool TransportSystemApp::hasVehicleTrips(int vehicleId) const {
        for (int i = 0; i < (int)trips.size(); i++) {
            if (trips[i]->getVehicleId() == vehicleId) return true;
        }
        return false;
    }

    bool TransportSystemApp::hasRouteTrips(int routeId) const {
        for (int i = 0; i < (int)trips.size(); i++) {
            if (trips[i]->getRouteId() == routeId) return true;
        }
        return false;
    }

    bool TransportSystemApp::hasTripDependencies(int tripId) const {
        for (int i = 0; i < (int)tickets.size(); i++) {
            if (tickets[i]->getTripId() == tripId) return true;
        }
        for (int i = 0; i < (int)dispatches.size(); i++) {
            if (dispatches[i].terminal->getTripId() == tripId) return true;
        }
        return false;
    }

    void TransportSystemApp::printVehicles(ostream& out) const {
        if (vehicles.empty()) { out << "Список автобусов пуст.\n"; return; }
        out << VEH_BORDER << "\n| " << pad("ID", 4) << " | " << pad("Тип", 14)
            << " | " << pad("Модель", 18) << " | " << pad("Госномер", 11)
            << " | " << pad("Места", 5) << " |\n" << VEH_BORDER << "\n";
        for (int i = 0; i < (int)vehicles.size(); i++) vehicles[i]->printRow(out);
        out << VEH_BORDER << "\n";
    }

    void TransportSystemApp::printRoutes(ostream& out) const {
        if (routes.empty()) { out << "Список маршрутов пуст.\n"; return; }
        out << RTE_BORDER << "\n| " << pad("ID", 4) << " | " << pad("Класс маршрута", 14)
            << " | " << pad("Откуда", 10) << " | " << pad("Куда", 10)
            << " | " << pad("Км", 5) << " | " << pad("Тариф", 6) << " |\n" << RTE_BORDER << "\n";
        for (int i = 0; i < (int)routes.size(); i++) routes[i]->printRow(out);
        out << RTE_BORDER << "\n";
    }

    void TransportSystemApp::printTrips(ostream& out) const {
        if (trips.empty()) { out << "Список рейсов пуст.\n"; return; }
        out << TRP_BORDER << "\n| " << pad("ID", 4) << " | " << pad("Тип", 13)
            << " | " << pad("Направление", 17) << " | " << pad("Дата", 10)
            << " | " << pad("Отпр.", 5) << " | " << pad("Автобус", 11)
            << " | " << pad("Места", 6) << " | " << pad("Цена", 6)
            << " | " << pad("Статус", 12) << " |\n" << TRP_BORDER << "\n";
        for (int i = 0; i < (int)trips.size(); i++) {
            Vehicle* v = findVehicleById(trips[i]->getVehicleId());
            string plate = v ? v->getPlate() : "Не назначен";
            int maxSeats = v ? v->getCapacity() : 0;
            int sold = countTripTickets(trips[i]->getId());
            trips[i]->printRow(out, plate, sold, maxSeats);
        }
        out << TRP_BORDER << "\n";
    }

    void TransportSystemApp::printTickets(ostream& out) const {
        if (tickets.empty()) { out << "Список билетов пуст.\n"; return; }
        out << TKT_BORDER << "\n| " << pad("ID", 4) << " | " << pad("Рейс", 5)
            << " | " << pad("Категория", 9) << " | " << pad("Пассажир", 17)
            << " | " << pad("Направление", 17) << " | " << pad("Цена", 6)
            << " | " << pad("Детали", 18) << " |\n" << TKT_BORDER << "\n";
        for (int i = 0; i < (int)tickets.size(); i++) tickets[i]->printRow(out);
        out << TKT_BORDER << "\n";
    }

    void TransportSystemApp::printDispatches(ostream& out) const {
        if (dispatches.empty()) { out << "Список ведомостей пуст.\n"; return; }
        out << DSP_BORDER << "\n| " << pad("ID", 4) << " | " << pad("Рейс", 5)
            << " | " << pad("Пункт посадки", 16) << " | " << pad("Город", 9)
            << " | " << pad("Пл", 3) << " | " << pad("Пасс", 4)
            << " | " << pad("Ведомость", 16) << " | " << pad("Условие посадки", 20) << " |\n" << DSP_BORDER << "\n";
        for (int i = 0; i < (int)dispatches.size(); i++) {
            int pax = countTripTickets(dispatches[i].terminal->getTripId());
            dispatches[i].terminal->printRow(out, dispatches[i].sheet, pax);
        }
        out << DSP_BORDER << "\n";
    }

    void TransportSystemApp::printCompletedTripsSummary(ostream& out) const {
        out << "\n=== ОТЧЕТ ПО ПРОВЕДЕННЫМ (ВЫПОЛНЕННЫМ) ПЕРЕВОЗКАМ ===\n";
        int completedCount = 0;
        int plannedCount = 0;
        int completedPax = 0;
        int completedCap = 0;
        float completedRev = 0.0f;
        int plannedPax = 0;
        float plannedRev = 0.0f;

        for (int i = 0; i < (int)trips.size(); i++) {
            if (trips[i]->getStatus() == TRIP_COMPLETED) completedCount++;
            else plannedCount++;
        }

        if (completedCount == 0) {
            out << "Выполненные рейсы отсутствуют.\n";
        } else {
            out << RPT_BORDER << "\n| " << pad("Рейс", 5) << " | " << pad("Направление", 17)
                << " | " << pad("Дата и время", 16) << " | " << pad("Автобус", 11)
                << " | " << pad("Пасс", 6) << " | " << pad("Загр.%", 6)
                << " | " << pad("Выручка", 8) << " |\n" << RPT_BORDER << "\n";
            for (int i = 0; i < (int)trips.size(); i++) {
                Trip* t = trips[i];
                if (t->getStatus() != TRIP_COMPLETED) continue;
                Vehicle* v = findVehicleById(t->getVehicleId());
                string plate = v ? v->getPlate() : "-";
                int cap = v ? v->getCapacity() : 0;
                int sold = countTripTickets(t->getId());
                float rev = calcTripRevenue(t->getId());
                float loadPct = cap > 0 ? (sold * 100.0f / cap) : 0.0f;

                completedPax += sold;
                completedCap += cap;
                completedRev += rev;

                string dtStr = t->getDepDate() + " " + t->getDepTime();
                string paxStr = to_string(sold) + "/" + to_string(cap);
                out << "| " << pad(to_string(t->getId()), 5)
                    << " | " << pad(t->getDirection(), 17)
                    << " | " << pad(dtStr, 16)
                    << " | " << pad(plate, 11)
                    << " | " << pad(paxStr, 6)
                    << " | " << pad(formatFloat(loadPct, 1) + "%", 6)
                    << " | " << pad(formatFloat(rev, 2), 8) << " |\n";
            }
            out << RPT_BORDER << "\n";
        }

        for (int i = 0; i < (int)trips.size(); i++) {
            if (trips[i]->getStatus() == TRIP_PLANNED) {
                plannedPax += countTripTickets(trips[i]->getId());
                plannedRev += calcTripRevenue(trips[i]->getId());
            }
        }

        float avgLoad = completedCap > 0 ? (completedPax * 100.0f / completedCap) : 0.0f;
        out << "ИТОГИ ПО ВЫПОЛНЕННЫМ ПЕРЕВОЗКАМ:\n"
            << "  Выполнено рейсов:            " << completedCount << "\n"
            << "  Перевезено пассажиров:       " << completedPax << " чел.\n"
            << "  Средняя загрузка автобусов:  " << formatFloat(avgLoad, 1) << " %\n"
            << "  Выручка (выполненные рейсы): " << formatFloat(completedRev, 2) << " BYN\n"
            << "ТЕКУЩИЕ ЗАПЛАНИРОВАННЫЕ ПЕРЕВОЗКИ:\n"
            << "  Запланировано рейсов:        " << plannedCount << "\n"
            << "  Предварительно продано мест: " << plannedPax << " (на сумму " << formatFloat(plannedRev, 2) << " BYN)\n";
    }

    void TransportSystemApp::printTripDetailedReport(ostream& out, int tripId) const {
        Trip* t = findTripById(tripId);
        if (!t) { out << "Рейс не найден.\n"; return; }
        Vehicle* v = findVehicleById(t->getVehicleId());
        RouteBase* r = findRouteById(t->getRouteId());
        int sold = countTripTickets(tripId);
        int cap = v ? v->getCapacity() : 0;
        float rev = calcTripRevenue(tripId);

        out << "\n=== ВЕДОМОСТЬ ПО РЕЙСУ №" << t->getId() << " ===\n"
            << "Направление:  " << t->getDirection()
            << (r ? " (" + r->getRouteKind() + ", " + to_string((int)r->getDistance()) + " км)" : "") << "\n"
            << "Отправление:  " << t->getDepDate() << " в " << t->getDepTime() << " [" << t->getScheduleKind() << "]\n"
            << "Статус рейса: " << t->getStatusName() << "\n"
            << "Автобус:      " << (v ? v->getModel() + " (" + v->getPlate() + ", мест: " + to_string(cap) + ")" : "Не назначен") << "\n"
            << "Продано мест: " << sold << " из " << cap << " | Выручка: " << formatFloat(rev, 2) << " BYN\n";

        bool hasSheet = false;
        for (int i = 0; i < (int)dispatches.size(); i++) {
            if (dispatches[i].terminal->getTripId() == tripId) {
                if (!hasSheet) { out << "Посадочные ведомости:\n"; hasSheet = true; }
                out << "  - " << dispatches[i].terminal->getTerminalName()
                    << " (" << dispatches[i].terminal->getCity()
                    << ", пл. " << dispatches[i].terminal->getPlatform()
                    << "): " << dispatches[i].sheet->getPassType()
                    << " [" << dispatches[i].sheet->getAccessRule() << "]\n";
            }
        }
        if (!hasSheet) out << "Посадочная ведомость еще не оформлена.\n";

        out << "Пассажиры рейса:\n";
        bool anyPax = false;
        for (int i = 0; i < (int)tickets.size(); i++) {
            if (tickets[i]->getTripId() == tripId) {
                if (!anyPax) {
                    out << TKT_BORDER << "\n| " << pad("ID", 4) << " | " << pad("Рейс", 5)
                        << " | " << pad("Категория", 9) << " | " << pad("Пассажир", 17)
                        << " | " << pad("Направление", 17) << " | " << pad("Цена", 6)
                        << " | " << pad("Детали", 18) << " |\n" << TKT_BORDER << "\n";
                    anyPax = true;
                }
                tickets[i]->printRow(out);
            }
        }
        if (anyPax) out << TKT_BORDER << "\n";
        else out << "  Билеты на данный рейс отсутствуют.\n";
    }

    void TransportSystemApp::menuVehicles() {
        int ch = -1;
        while (ch != 0) {
            cout << "\n==============================================================\n"
                 << "   1. АВТОПАРК (учет транспортных средств)\n"
                 << "==============================================================\n"
                 << "1. Просмотр автобусов на экране\n"
                 << "2. Вывод списка автобусов в файл (lab6_vehicles.txt)\n"
                 << "3. Добавить автобус\n"
                 << "4. Редактировать автобус по ID\n"
                 << "5. Удалить автобус по ID\n"
                 << "0. Назад в главное меню\n"
                 << "--------------------------------------------------------------\n";
            ch = readInt("Ваш выбор: ", 0, 5);
            if (cin.eof()) return;

            if (ch == 1) {
                printVehicles(cout);
            } else if (ch == 2) {
                ofstream fout("lab6_vehicles.txt");
                printVehicles(fout);
                cout << "Сохранено в файл lab6_vehicles.txt!\n";
            } else if (ch == 3) {
                cout << "Выберите тип транспорта:\n"
                     << "1. Микроавтобус (Mercedes Sprinter, 15 мест)\n"
                     << "2. Пригородный автобус (МАЗ-203, 32 места)\n"
                     << "3. Туристический лайнер (MAN Lion's Coach, 48 мест)\n"
                     << "0. Назад\n";
                int t = readInt("Тип (0-3): ", 0, 3);
                if (t == 0) continue;
                string plate;
                if (!readStrOrBack("Госномер (0 - отмена): ", plate)) continue;
                Vehicle* v = makeVehicle((VehicleType)t, nextVehicleId++, plate);
                if (v) {
                    vehicles.push_back(v);
                    cout << "Добавлен автобус №" << v->getId() << " (" << v->getKindName() << ", " << v->getModel() << ").\n";
                }
            } else if (ch == 4) {
                printVehicles(cout);
                int id = readInt("Введите ID автобуса (0 - назад): ", 0, 999999);
                if (id == 0) continue;
                Vehicle* v = findVehicleById(id);
                if (!v) { cout << "Автобус не найден.\n"; continue; }
                string m, pl;
                if (!readStrOrBack("Новая модель (0 - отмена): ", m)) continue;
                if (!readStrOrBack("Новый госномер (0 - отмена): ", pl)) continue;
                int cap = readInt("Новая вместимость (5-120): ", 5, 120);
                v->setModel(m);
                v->setPlate(pl);
                v->setCapacity(cap);
                cout << "Данные автобуса обновлены!\n";
            } else if (ch == 5) {
                printVehicles(cout);
                int id = readInt("Введите ID для удаления (0 - назад): ", 0, 999999);
                if (id == 0) continue;
                if (hasVehicleTrips(id)) {
                    cout << "Нельзя удалить автобус №" << id << ": на него назначены рейсы!\n";
                    continue;
                }
                bool removed = false;
                for (int i = 0; i < (int)vehicles.size(); i++) {
                    if (vehicles[i]->getId() == id) {
                        delete vehicles[i];
                        vehicles.erase(vehicles.begin() + i);
                        removed = true;
                        break;
                    }
                }
                cout << (removed ? "Автобус удален из автопарка!\n" : "ID не найден.\n");
            }
        }
    }

    void TransportSystemApp::menuRoutes() {
        int ch = -1;
        while (ch != 0) {
            cout << "\n==============================================================\n"
                 << "   2. СПРАВОЧНИК МАРШРУТОВ\n"
                 << "==============================================================\n"
                 << "1. Просмотр маршрутов на экране\n"
                 << "2. Вывод маршрутов в файл (lab6_routes.txt)\n"
                 << "3. Добавить маршрут\n"
                 << "4. Редактировать маршрут по ID\n"
                 << "5. Удалить маршрут по ID\n"
                 << "0. Назад в главное меню\n"
                 << "--------------------------------------------------------------\n";
            ch = readInt("Ваш выбор: ", 0, 5);
            if (cin.eof()) return;

            if (ch == 1) {
                printRoutes(cout);
            } else if (ch == 2) {
                ofstream fout("lab6_routes.txt");
                printRoutes(fout);
                cout << "Сохранено в файл lab6_routes.txt!\n";
            } else if (ch == 3) {
                vector<RouteTypeEntry>& reg = RouteBase::getRegistry();
                cout << "Доступные классы маршрутов:\n";
                for (int i = 0; i < (int)reg.size(); i++) {
                    cout << (i + 1) << ". " << reg[i].typeName << "\n";
                }
                cout << "0. Назад\n";
                int choice = readInt("Выберите класс (0-" + to_string(reg.size()) + "): ", 0, (int)reg.size());
                if (choice == 0) continue;

                RouteBase* rt = RouteBase::createRoute(choice - 1);
                if (rt) {
                    rt->setId(nextRouteId++);
                    string from, to;
                    if (!readStrOrBack("Откуда (0 - отмена): ", from)) { delete rt; nextRouteId--; continue; }
                    if (!readStrOrBack("Куда (0 - отмена): ", to)) { delete rt; nextRouteId--; continue; }
                    float dist = readFloat("Дистанция (км): ", 1.0f, 10000.0f);
                    float fare = readFloat("Базовый тариф (BYN): ", 1.0f, 500.0f);
                    rt->setFromCity(from);
                    rt->setToCity(to);
                    rt->setDistance(dist);
                    rt->setBaseFare(fare);
                    routes.push_back(rt);
                    cout << "Маршрут №" << rt->getId() << " (" << rt->getDirection() << ") добавлен!\n";
                }
            } else if (ch == 4) {
                printRoutes(cout);
                int id = readInt("Введите ID маршрута (0 - назад): ", 0, 999999);
                if (id == 0) continue;
                RouteBase* r = findRouteById(id);
                if (!r) { cout << "Маршрут не найден.\n"; continue; }
                string from, to;
                if (!readStrOrBack("Новый пункт отправления (0 - отмена): ", from)) continue;
                if (!readStrOrBack("Новый пункт назначения (0 - отмена): ", to)) continue;
                r->setFromCity(from);
                r->setToCity(to);
                r->setDistance(readFloat("Новая дистанция (км): ", 1.0f, 10000.0f));
                r->setBaseFare(readFloat("Новый тариф (BYN): ", 1.0f, 500.0f));
                cout << "Маршрут обновлен!\n";
            } else if (ch == 5) {
                printRoutes(cout);
                int id = readInt("Введите ID маршрута для удаления (0 - назад): ", 0, 999999);
                if (id == 0) continue;
                if (hasRouteTrips(id)) {
                    cout << "Нельзя удалить маршрут №" << id << ": по нему существуют рейсы!\n";
                    continue;
                }
                bool removed = false;
                for (int i = 0; i < (int)routes.size(); i++) {
                    if (routes[i]->getId() == id) {
                        delete routes[i];
                        routes.erase(routes.begin() + i);
                        removed = true;
                        break;
                    }
                }
                cout << (removed ? "Маршрут удален!\n" : "ID не найден.\n");
            }
        }
    }

    void TransportSystemApp::menuTrips() {
        int ch = -1;
        while (ch != 0) {
            cout << "\n==============================================================\n"
                 << "   3. РЕЙСЫ И РАСПИСАНИЕ\n"
                 << "==============================================================\n"
                 << "1. Просмотр всех рейсов на экране\n"
                 << "2. Вывод расписания рейсов в файл (lab6_trips.txt)\n"
                 << "3. Назначить новый рейс (выбор маршрута и автобуса)\n"
                 << "4. Клонировать существующий рейс на новую дату/время\n"
                 << "5. Редактировать рейс / отметить как выполненный\n"
                 << "6. Удалить рейс по ID\n"
                 << "0. Назад в главное меню\n"
                 << "--------------------------------------------------------------\n";
            ch = readInt("Ваш выбор: ", 0, 6);
            if (cin.eof()) return;

            if (ch == 1) {
                printTrips(cout);
            } else if (ch == 2) {
                ofstream fout("lab6_trips.txt");
                printTrips(fout);
                cout << "Сохранено в файл lab6_trips.txt!\n";
            } else if (ch == 3) {
                if (routes.empty() || vehicles.empty()) {
                    cout << "Сначала добавьте хотя бы один маршрут и один автобус!\n";
                    continue;
                }
                printRoutes(cout);
                int rId = readInt("Выберите ID маршрута (0 - отмена): ", 0, 999999);
                if (rId == 0) continue;
                RouteBase* r = findRouteById(rId);
                if (!r) { cout << "Маршрут не найден!\n"; continue; }

                printVehicles(cout);
                int vId = readInt("Выберите ID автобуса (0 - отмена): ", 0, 999999);
                if (vId == 0) continue;
                Vehicle* v = findVehicleById(vId);
                if (!v) { cout << "Автобус не найден!\n"; continue; }

                cout << "Тип расписания:\n1. Будний день\n2. Выходной\n3. Праздничный\n0. Назад\n";
                int k = readInt("Выбор (0-3): ", 0, 3);
                if (k == 0) continue;
                string dt, tm;
                if (!readStrOrBack("Дата отправления (например 30.11.2026, 0 - отмена): ", dt)) continue;
                if (!readStrOrBack("Время отправления (например 09:30, 0 - отмена): ", tm)) continue;
                int st = readInt("Статус (0 - Запланирован, 1 - Выполнен): ", 0, 1);

                int newId = nextTripId++;
                Trip* t = nullptr;
                if (k == 1) t = new WeekdayTrip(newId, r->getId(), v->getId(), r->getDirection(), dt, tm, r->getBaseFare(), (TripStatus)st);
                else if (k == 2) t = new WeekendTrip(newId, r->getId(), v->getId(), r->getDirection(), dt, tm, r->getBaseFare(), (TripStatus)st);
                else t = new HolidayTrip(newId, r->getId(), v->getId(), r->getDirection(), dt, tm, r->getBaseFare(), (TripStatus)st);
                trips.push_back(t);
                cout << "Рейс №" << newId << " (" << t->getDirection() << ", " << dt << " " << tm << ") создан!\n";
            } else if (ch == 4) {
                if (trips.empty()) { cout << "Список рейсов пуст!\n"; continue; }
                printTrips(cout);
                int srcId = readInt("Введите ID рейса для клонирования (0 - назад): ", 0, 999999);
                if (srcId == 0) continue;
                Trip* src = findTripById(srcId);
                if (!src) { cout << "Рейс не найден!\n"; continue; }

                Trip* copy = src->clone();
                copy->setId(nextTripId++);
                copy->setStatus(TRIP_PLANNED);
                string newDate, newTime;
                if (readStrOrBack("Новая дата для копии (или 0 для текущей даты): ", newDate)) {
                    copy->setDepDate(newDate);
                }
                if (readStrOrBack("Новое время для копии (или 0 для текущего времени): ", newTime)) {
                    copy->setDepTime(newTime);
                }
                trips.push_back(copy);
                cout << "Создана копия рейса №" << copy->getId()
                     << " (" << copy->getScheduleKind() << ", " << copy->getDirection()
                     << ", статус: " << copy->getStatusName() << ")!\n";
            } else if (ch == 5) {
                printTrips(cout);
                int id = readInt("Введите ID рейса (0 - назад): ", 0, 999999);
                if (id == 0) continue;
                Trip* t = findTripById(id);
                if (!t) { cout << "Рейс не найден.\n"; continue; }

                cout << "1. Отметить рейс как ВЫПОЛНЕННЫЙ\n"
                     << "2. Изменить дату, время, автобус и цену\n"
                     << "0. Отмена\n";
                int act = readInt("Выбор: ", 0, 2);
                if (act == 0) continue;
                if (act == 1) {
                    t->setStatus(TRIP_COMPLETED);
                    cout << "Рейс №" << id << " переведен в статус «Выполнен»!\n";
                } else {
                    string dt, tm;
                    if (!readStrOrBack("Новая дата (0 - отмена): ", dt)) continue;
                    if (!readStrOrBack("Новое время (0 - отмена): ", tm)) continue;
                    printVehicles(cout);
                    int vId = readInt("Новый ID автобуса (0 - отмена): ", 0, 999999);
                    if (vId == 0) continue;
                    Vehicle* v = findVehicleById(vId);
                    if (!v) { cout << "Автобус не найден.\n"; continue; }
                    int sold = countTripTickets(id);
                    if (v->getCapacity() < sold) {
                        cout << "Ошибка: вместимость автобуса (" << v->getCapacity() << ") меньше проданных билетов (" << sold << ")!\n";
                        continue;
                    }
                    float pr = readFloat("Новая базовая цена (BYN): ", 1.0f, 500.0f);
                    int st = readInt("Статус (0 - Запланирован, 1 - Выполнен): ", 0, 1);
                    t->setDepDate(dt);
                    t->setDepTime(tm);
                    t->setVehicleId(vId);
                    t->setPrice(pr);
                    t->setStatus((TripStatus)st);
                    cout << "Рейс обновлен!\n";
                }
            } else if (ch == 6) {
                printTrips(cout);
                int id = readInt("Введите ID для удаления (0 - назад): ", 0, 999999);
                if (id == 0) continue;
                if (hasTripDependencies(id)) {
                    cout << "Нельзя удалить рейс №" << id << ": по нему оформлены билеты или посадочные ведомости!\n";
                    continue;
                }
                bool removed = false;
                for (int i = 0; i < (int)trips.size(); i++) {
                    if (trips[i]->getId() == id) {
                        delete trips[i];
                        trips.erase(trips.begin() + i);
                        removed = true;
                        break;
                    }
                }
                cout << (removed ? "Рейс удален!\n" : "ID не найден.\n");
            }
        }
    }

    void TransportSystemApp::menuTickets() {
        int ch = -1;
        while (ch != 0) {
            cout << "\n==============================================================\n"
                 << "   4. УЧЕТ И ПРОДАЖА БИЛЕТОВ\n"
                 << "==============================================================\n"
                 << "1. Просмотр всех билетов на экране\n"
                 << "2. Вывод билетов в файл (lab6_tickets.txt)\n"
                 << "3. Оформить билет на рейс\n"
                 << "4. Редактировать билет по ID\n"
                 << "5. Удалить / вернуть билет по ID\n"
                 << "0. Назад в главное меню\n"
                 << "--------------------------------------------------------------\n";
            ch = readInt("Ваш выбор: ", 0, 5);
            if (cin.eof()) return;

            if (ch == 1) {
                printTickets(cout);
            } else if (ch == 2) {
                ofstream fout("lab6_tickets.txt");
                printTickets(fout);
                cout << "Сохранено в файл lab6_tickets.txt!\n";
            } else if (ch == 3) {
                if (trips.empty()) { cout << "Нет доступных рейсов!\n"; continue; }
                printTrips(cout);
                int tId = readInt("Введите ID рейса для оформления билета (0 - отмена): ", 0, 999999);
                if (tId == 0) continue;
                Trip* t = findTripById(tId);
                if (!t) { cout << "Рейс не найден!\n"; continue; }
                if (t->getStatus() == TRIP_COMPLETED) {
                    cout << "Рейс уже выполнен, продажа билетов закрыта!\n";
                    continue;
                }
                Vehicle* v = findVehicleById(t->getVehicleId());
                int cap = v ? v->getCapacity() : 0;
                int sold = countTripTickets(tId);
                if (sold >= cap) {
                    cout << "Все места на рейс №" << tId << " (" << sold << "/" << cap << ") заняты!\n";
                    continue;
                }

                cout << "Свободных мест на рейсе: " << (cap - sold) << " | Базовая цена: " << formatFloat(t->getPrice(), 2) << " BYN\n"
                     << "Тип билета:\n"
                     << "1. Обычный (указывается номер места)\n"
                     << "2. Льготный (скидка % и номер документа)\n"
                     << "3. VIP (повышенный тариф +20%, опция багажа)\n"
                     << "0. Назад\n";
                int k = readInt("Выбор (0-3): ", 0, 3);
                if (k == 0) continue;
                string name;
                if (!readStrOrBack("ФИО пассажира (0 - отмена): ", name)) continue;

                TicketBase* tk = nullptr;
                int newId = nextTicketId++;
                if (k == 1) {
                    int seat = readInt("Номер места (1-" + to_string(cap) + "): ", 1, cap);
                    RegularTicketSpec spec(newId, tId, name, t->getDirection(), t->getPrice(), seat);
                    tk = makeTicket(&spec);
                } else if (k == 2) {
                    int disc = readInt("Процент скидки (5-90): ", 5, 90);
                    string doc;
                    if (!readStrOrBack("Номер льготного документа (0 - отмена): ", doc)) { nextTicketId--; continue; }
                    DiscountTicketSpec spec(newId, tId, name, t->getDirection(), t->getPrice(), disc, doc);
                    tk = makeTicket(&spec);
                } else {
                    int lug = readInt("Доп. багаж (+5 BYN)? (1 - Да, 0 - Нет): ", 0, 1);
                    VipTicketSpec spec(newId, tId, name, t->getDirection(), t->getPrice(), lug == 1);
                    tk = makeTicket(&spec);
                }
                if (tk) {
                    tickets.push_back(tk);
                    cout << "Оформлен билет №" << tk->getId() << " на рейс №" << tId
                         << " (" << tk->getCategory() << "), к оплате: " << formatFloat(tk->getFinalPrice(), 2) << " BYN.\n";
                }
            } else if (ch == 4) {
                printTickets(cout);
                int id = readInt("Введите ID билета (0 - назад): ", 0, 999999);
                if (id == 0) continue;
                bool found = false;
                for (int i = 0; i < (int)tickets.size(); i++) {
                    if (tickets[i]->getId() == id) {
                        string n;
                        if (!readStrOrBack("Новое ФИО пассажира (0 - отмена): ", n)) break;
                        float p = readFloat("Новая итоговая цена (BYN): ", 0.0f, 1000.0f);
                        tickets[i]->setPassengerName(n);
                        tickets[i]->setFinalPrice(p);
                        found = true;
                        break;
                    }
                }
                cout << (found ? "Данные билета обновлены!\n" : "Билет не найден.\n");
            } else if (ch == 5) {
                printTickets(cout);
                int id = readInt("Введите ID билета для удаления/возврата (0 - назад): ", 0, 999999);
                if (id == 0) continue;
                bool removed = false;
                for (int i = 0; i < (int)tickets.size(); i++) {
                    if (tickets[i]->getId() == id) {
                        delete tickets[i];
                        tickets.erase(tickets.begin() + i);
                        removed = true;
                        break;
                    }
                }
                cout << (removed ? "Билет удален, место освобождено!\n" : "ID не найден.\n");
            }
        }
    }

    void TransportSystemApp::menuDispatches() {
        int ch = -1;
        while (ch != 0) {
            cout << "\n==============================================================\n"
                 << "   5. ДИСПЕТЧЕРСКИЕ ПУНКТЫ И ПОСАДОЧНЫЕ ВЕДОМОСТИ\n"
                 << "==============================================================\n"
                 << "1. Просмотр ведомостей на экране\n"
                 << "2. Вывод таблицы ведомостей в файл (lab6_dispatches.txt)\n"
                 << "3. Оформить пункт посадки и выпустить ведомость\n"
                 << "4. Редактировать ведомость по ID\n"
                 << "5. Удалить ведомость по ID\n"
                 << "0. Назад в главное меню\n"
                 << "--------------------------------------------------------------\n";
            ch = readInt("Ваш выбор: ", 0, 5);
            if (cin.eof()) return;

            if (ch == 1) {
                printDispatches(cout);
            } else if (ch == 2) {
                ofstream fout("lab6_dispatches.txt");
                printDispatches(fout);
                cout << "Сохранено в файл lab6_dispatches.txt!\n";
            } else if (ch == 3) {
                if (trips.empty()) { cout << "Список рейсов пуст!\n"; continue; }
                printTrips(cout);
                int tId = readInt("Выберите ID рейса для посадки (0 - отмена): ", 0, 999999);
                if (tId == 0) continue;
                if (!findTripById(tId)) { cout << "Рейс не найден!\n"; continue; }

                cout << "Тип диспетчерского пункта:\n"
                     << "1. Обычный перрон\n"
                     << "2. VIP-терминал\n"
                     << "3. Экспресс-перрон\n"
                     << "0. Назад\n";
                int k = readInt("Выбор (0-3): ", 0, 3);
                if (k == 0) continue;
                string city;
                if (!readStrOrBack("Город автовокзала (0 - отмена): ", city)) continue;
                int plat = readInt("Номер платформы (1-20): ", 1, 20);

                int newId = nextDispatchId++;
                DispatchPoint* term = nullptr;
                if (k == 1) term = new StandardDispatch(newId, tId, city, plat);
                else if (k == 2) term = new VipDispatch(newId, tId, city, plat);
                else term = new ExpressDispatch(newId, tId, city, plat);

                BoardingSheet* sheet = term->createBoardingSheet();
                sheet->setDocId(newId);
                dispatches.push_back({ term, sheet });
                cout << "Оформлена ведомость №" << newId << " (" << sheet->getPassType() << ") для рейса №" << tId << "!\n";
            } else if (ch == 4) {
                printDispatches(cout);
                int id = readInt("Введите ID ведомости (0 - назад): ", 0, 999999);
                if (id == 0) continue;
                bool found = false;
                for (int i = 0; i < (int)dispatches.size(); i++) {
                    if (dispatches[i].terminal->getId() == id) {
                        string city;
                        if (!readStrOrBack("Новый город (0 - отмена): ", city)) break;
                        int plat = readInt("Новая платформа (1-20): ", 1, 20);
                        dispatches[i].terminal->setCity(city);
                        dispatches[i].terminal->setPlatform(plat);
                        delete dispatches[i].sheet;
                        dispatches[i].sheet = dispatches[i].terminal->createBoardingSheet();
                        dispatches[i].sheet->setDocId(id);
                        found = true;
                        break;
                    }
                }
                cout << (found ? "Пункт посадки и ведомость перевыпущены!\n" : "Запись не найдена.\n");
            } else if (ch == 5) {
                printDispatches(cout);
                int id = readInt("Введите ID для удаления (0 - назад): ", 0, 999999);
                if (id == 0) continue;
                bool removed = false;
                for (int i = 0; i < (int)dispatches.size(); i++) {
                    if (dispatches[i].terminal->getId() == id) {
                        delete dispatches[i].sheet;
                        delete dispatches[i].terminal;
                        dispatches.erase(dispatches.begin() + i);
                        removed = true;
                        break;
                    }
                }
                cout << (removed ? "Ведомость удалена!\n" : "ID не найден.\n");
            }
        }
    }

    void TransportSystemApp::menuReports() {
        int ch = -1;
        while (ch != 0) {
            cout << "\n==============================================================\n"
                 << "   6. ОТЧЕТНОСТЬ ПО ПРОВЕДЕННЫМ ПЕРЕВОЗКАМ\n"
                 << "==============================================================\n"
                 << "1. Сводный отчет по проведенным перевозкам (на экран)\n"
                 << "2. Детальная ведомость по выбранному рейсу\n"
                 << "3. Сохранить полный отчет учета перевозок в файл (lab6_report.txt)\n"
                 << "0. Назад в главное меню\n"
                 << "--------------------------------------------------------------\n";
            ch = readInt("Ваш выбор: ", 0, 3);
            if (cin.eof()) return;

            if (ch == 1) {
                printCompletedTripsSummary(cout);
            } else if (ch == 2) {
                printTrips(cout);
                int tId = readInt("Введите ID рейса (0 - назад): ", 0, 999999);
                if (tId == 0) continue;
                printTripDetailedReport(cout, tId);
            } else if (ch == 3) {
                saveFullReportToFile("lab6_report.txt");
                cout << "Полный отчет по проведенным перевозкам сохранен в файл lab6_report.txt!\n";
            }
        }
    }

}
