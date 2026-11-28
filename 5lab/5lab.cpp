#include "5lab.h"
#include <cstdlib>

using namespace std;

namespace Lab5 {

    const string BUSES_FILE      = "lab5_buses.txt";
    const string TRIPS_PASS_FILE = "lab5_trips_passengers.txt";
    const string OPERATIONS_FILE = "lab5_operations.txt";
    const string WAITLIST_FILE   = "lab5_waitlist.txt";

    AgencySystem::AgencySystem() {
        nextTripId = 101;
        nextWaitId = 1;
        nextOpId = 1;
    }

    bool AgencySystem::findTripById(int tripId, Trip& outTrip) const {
        vector<Trip> v = pqToVec(schedulePQ);
        for (int i = 0; i < (int)v.size(); i++) {
            if (v[i].getTripId() == tripId) { outTrip = v[i]; return true; }
        }
        return false;
    }

    bool AgencySystem::updateTripInPQ(const Trip& updated) {
        vector<Trip> v = pqToVec(schedulePQ);
        bool ok = false;
        for (int i = 0; i < (int)v.size(); i++) {
            if (v[i].getTripId() == updated.getTripId()) {
                v[i] = updated;
                ok = true;
                break;
            }
        }
        schedulePQ = vecToPq(v);
        return ok;
    }

    bool AgencySystem::popFirstWaiterForTrip(int tripId, WaitlistEntry& outEntry) {
        queue<WaitlistEntry> temp;
        bool found = false;
        while (!waitQueue.empty()) {
            WaitlistEntry cur = waitQueue.front();
            waitQueue.pop();
            if (!found && cur.getTripId() == tripId) {
                outEntry = cur;
                found = true;
            } else {
                temp.push(cur);
            }
        }
        waitQueue.swap(temp);
        return found;
    }

    bool AgencySystem::chooseBusFromPark(Bus& outBus) const {
        if (busPark.empty()) {
            cout << "Автопарк пуст! Сначала добавьте автобус в разделе «Автопарк».\n";
            return false;
        }
        cout << "\nДоступные автобусы из автопарка:\n";
        printBuses(cout);
        int idx = readInt("Выберите номер автобуса (1-" + to_string(busPark.size()) + ", 0 - назад): ", 0, (int)busPark.size());
        if (idx == 0) return false;
        outBus = busPark[idx - 1];
        return true;
    }

    void AgencySystem::printBuses(ostream& out) const {
        if (busPark.empty()) { out << "Автопарк пуст.\n"; return; }
        printBusHeader(out);
        for (int i = 0; i < (int)busPark.size(); i++) {
            out << "| " << pad(to_string(i + 1), 2) << " | " << busPark[i] << "\n";
        }
        out << BUS_BORDER << "\n";
    }

    void AgencySystem::printTrips(ostream& out, int limit) const {
        if (schedulePQ.empty()) { out << "Расписание пусто.\n"; return; }
        printTripHeader(out);
        priority_queue<Trip> copy = schedulePQ;
        int cnt = 0;
        while (!copy.empty()) {
            out << copy.top() << "\n";
            copy.pop();
            cnt++;
            if (limit > 0 && cnt >= limit) break;
        }
        out << TRIP_BORDER << "\n";
        if (limit > 0 && (int)schedulePQ.size() > limit) {
            out << "(Показано " << limit << " ближайших рейсов из " << schedulePQ.size() << ")\n";
        }
    }

    void AgencySystem::printWaitlist(ostream& out) const {
        if (waitQueue.empty()) { out << "Лист ожидания пуст.\n"; return; }
        printWaitHeader(out);
        queue<WaitlistEntry> copy = waitQueue;
        while (!copy.empty()) { out << copy.front() << "\n"; copy.pop(); }
        out << WAIT_BORDER << "\n";
    }

    void AgencySystem::printOperations(ostream& out) const {
        if (opStack.empty()) { out << "Журнал операций пуст.\n"; return; }
        printOpHeader(out);
        stack<Operation, vector<Operation>> copy = opStack;
        while (!copy.empty()) { out << copy.top() << "\n"; copy.pop(); }
        out << OP_BORDER << "\n";
    }

    void AgencySystem::printTripPassengers(int tripId) const {
        Trip tr;
        if (!findTripById(tripId, tr)) {
            cout << "Рейс №" << tripId << " не найден!\n";
            return;
        }
        cout << "\nРейс №" << tr.getTripId() << " | " << tr.getDateTimeStr()
             << " | " << tr.getDirection() << " | " << tr.getBusModel()
             << " (" << tr.getBusPlate() << ") | Мест: "
             << tr.getBookedCount() << "/" << tr.getCapacity() << "\n";

        const vector<Passenger>& pass = tr.getPassengers();
        if (pass.empty()) {
            cout << "На этот рейс пассажиры еще не записаны.\n";
            return;
        }
        printPassHeader(cout);
        for (int i = 0; i < (int)pass.size(); i++) {
            cout << pass[i] << "\n";
        }
        cout << PASS_BORDER << "\n";
    }

    void AgencySystem::manageTripPassengers(int tripId) {
        Trip tr;
        if (!findTripById(tripId, tr)) {
            cout << "Рейс №" << tripId << " не найден!\n";
            return;
        }
        int sub = -1;
        while (sub != 0) {
            printTripPassengers(tripId);
            if (tr.getBookedCount() < 2) break;
            cout << "Сортировка пассажиров этого рейса:\n"
                 << "1. По номеру места (1 -> N)\n"
                 << "2. По ФИО (А -> Я)\n"
                 << "3. По ФИО (Я -> А)\n"
                 << "0. Назад\n";
            sub = readInt("Ваш выбор (0-3): ", 0, 3);
            if (cin.eof() || sub == 0) break;
            tr.sortPassengers(sub);
            updateTripInPQ(tr);
            saveToFiles();
            cout << "Список пассажиров рейса №" << tripId << " отсортирован!\n";
        }
    }

    void AgencySystem::initTwoWeekSchedule() {
        busPark.clear();
        while (!schedulePQ.empty()) schedulePQ.pop();
        while (!waitQueue.empty()) waitQueue.pop();
        while (!opStack.empty()) opStack.pop();
        nextTripId = 101;
        nextWaitId = 1;
        nextOpId = 1;

        busPark.push_back(Bus("Mercedes Sprinter", "1245 AB-7", 15));
        busPark.push_back(Bus("VW Crafter",        "3311 OP-7", 15));
        busPark.push_back(Bus("Mercedes Sprinter", "8890 KE-7", 18));
        busPark.push_back(Bus("Ford Transit",      "4420 EM-7", 18));
        busPark.push_back(Bus("IVECO Daily",       "5501 BM-7", 20));

        const int hours[4] = { 8, 11, 15, 18 };
        const int mins[4]  = { 0, 30,  0, 30 };
        const string dirs[4] = { "Минск -> Витебск", "Витебск -> Минск", "Минск -> Витебск", "Витебск -> Минск" };

        string today = currentDateStr();
        vector<Trip> created;

        for (int day = 0; day < 14; day++) {
            int dateKey = 0;
            string dateStr = datePlusDays(day, dateKey);
            for (int slot = 0; slot < 4; slot++) {
                const Bus& b = busPark[slot];
                created.push_back(Trip(nextTripId++, dateStr, dateKey, hours[slot], mins[slot],
                    dirs[slot], b.getModel(), b.getPlateNumber(), b.getCapacity(), 25.00f));
            }
        }

        const string sampleNames[15] = {
            "Иванов И.И.", "Петров П.П.", "Сидорова А.В.", "Козлов Д.С.", "Морозова Т.Н.",
            "Кузнецов А.М.", "Васильев О.С.", "Новиков В.П.", "Волкова Е.А.", "Соколов М.И.",
            "Зайцев К.Л.", "Павлова Н.В.", "Семенов Г.Р.", "Орлов И.К.", "Федорова М.Д."
        };

        for (int i = 0; i < 15; i++) {
            string ph = "+3752910010" + string(i < 9 ? "0" : "") + to_string(i + 1);
            string pp = "MP10000" + string(i < 9 ? "0" : "") + to_string(i + 1);
            Passenger p(sampleNames[i], ph, pp, i + 1, created[0].getPrice());
            created[0].addPassenger(p);
            opStack.push(Operation(nextOpId++, "Заказ", created[0].getTripId(),
                created[0].getDirection(), created[0].getDateTimeStr(),
                p.getFullName(), p.getPhone(), p.getSeatNumber(), p.getPaidPrice(), today));
        }

        for (int i = 0; i < 5; i++) {
            Passenger p(sampleNames[i], "+37529222330" + to_string(i + 1), "HB20001" + to_string(i + 1), i + 1, 25.00f);
            created[1].addPassenger(p);
            opStack.push(Operation(nextOpId++, "Заказ", created[1].getTripId(),
                created[1].getDirection(), created[1].getDateTimeStr(),
                p.getFullName(), p.getPhone(), p.getSeatNumber(), p.getPaidPrice(), today));
        }
        for (int i = 5; i < 9; i++) {
            Passenger p(sampleNames[i], "+37529333440" + to_string(i + 1), "MC30001" + to_string(i + 1), i - 4, 25.00f);
            created[2].addPassenger(p);
            opStack.push(Operation(nextOpId++, "Заказ", created[2].getTripId(),
                created[2].getDirection(), created[2].getDateTimeStr(),
                p.getFullName(), p.getPhone(), p.getSeatNumber(), p.getPaidPrice(), today));
        }

        opStack.push(Operation(nextOpId++, "Отказ", created[2].getTripId(),
            created[2].getDirection(), created[2].getDateTimeStr(),
            "Григорьев А.Н.", "+375295556677", 10, 25.00f, today));

        waitQueue.push(WaitlistEntry(nextWaitId++, created[0].getTripId(),
            created[0].getDirection(), created[0].getDateTimeStr(),
            "Романова О.В.", "+375297778899", "BM4001122"));
        waitQueue.push(WaitlistEntry(nextWaitId++, created[0].getTripId(),
            created[0].getDirection(), created[0].getDateTimeStr(),
            "Тихонов С.П.", "+375298889900", "AB5002233"));

        schedulePQ = vecToPq(created);
    }

    void AgencySystem::loadFromFiles() {
        ifstream fBus(BUSES_FILE), fTrips(TRIPS_PASS_FILE), fOps(OPERATIONS_FILE), fWait(WAITLIST_FILE);
        if (!fBus.is_open() && !fTrips.is_open() && !fOps.is_open() && !fWait.is_open()) {
            initTwoWeekSchedule();
            saveToFiles();
            return;
        }

        busPark.clear();
        while (!schedulePQ.empty()) schedulePQ.pop();
        while (!waitQueue.empty()) waitQueue.pop();
        while (!opStack.empty()) opStack.pop();
        nextTripId = 101;
        nextWaitId = 1;
        nextOpId = 1;

        vector<string> p;
        string line;

        while (fBus.is_open() && getline(fBus, line)) {
            if (line.empty()) continue;
            splitLine(line, p, 3);
            if (p.size() >= 3) busPark.push_back(Bus(p[0], p[1], atoi(p[2].c_str())));
        }
        if (busPark.empty() && !fBus.is_open()) {
            busPark.push_back(Bus("Mercedes Sprinter", "1245 AB-7", 15));
            busPark.push_back(Bus("VW Crafter",        "3311 OP-7", 15));
            busPark.push_back(Bus("Mercedes Sprinter", "8890 KE-7", 18));
            busPark.push_back(Bus("Ford Transit",      "4420 EM-7", 18));
        }

        vector<Trip> loadedTrips;
        while (fTrips.is_open() && getline(fTrips, line)) {
            if (line.empty()) continue;
            if (line.rfind("[TRIP] ", 0) == 0) {
                splitLine(line.substr(7), p, 10);
                if (p.size() < 10) continue;
                int id = atoi(p[0].c_str());
                loadedTrips.push_back(Trip(id, p[1], atoi(p[9].c_str()),
                    atoi(p[2].c_str()), atoi(p[3].c_str()), p[4], p[5], p[6],
                    atoi(p[7].c_str()), (float)atof(p[8].c_str())));
                if (id >= nextTripId) nextTripId = id + 1;
            } else if (line.rfind("[PASS] ", 0) == 0 && !loadedTrips.empty()) {
                splitLine(line.substr(7), p, 5);
                if (p.size() < 5) continue;
                loadedTrips.back().addPassenger(Passenger(
                    p[0], p[1], p[2], atoi(p[3].c_str()), (float)atof(p[4].c_str())
                ));
            }
        }
        schedulePQ = vecToPq(loadedTrips);

        while (fOps.is_open() && getline(fOps, line)) {
            if (line.empty()) continue;
            splitLine(line, p, 10);
            if (p.size() < 10) continue;
            int id = atoi(p[0].c_str());
            opStack.push(Operation(id, p[1], atoi(p[2].c_str()), p[3], p[4],
                p[5], p[6], atoi(p[7].c_str()), (float)atof(p[8].c_str()), p[9]));
            if (id >= nextOpId) nextOpId = id + 1;
        }

        while (fWait.is_open() && getline(fWait, line)) {
            if (line.empty()) continue;
            splitLine(line, p, 7);
            if (p.size() < 7) continue;
            int id = atoi(p[0].c_str());
            waitQueue.push(WaitlistEntry(id, atoi(p[1].c_str()), p[2], p[3], p[4], p[5], p[6]));
            if (id >= nextWaitId) nextWaitId = id + 1;
        }
    }

    void AgencySystem::saveToFiles() const {
        ofstream fBus(BUSES_FILE);
        for (int i = 0; i < (int)busPark.size(); i++) {
            fBus << busPark[i].getModel() << ';' << busPark[i].getPlateNumber() << ';' << busPark[i].getCapacity() << "\n";
        }

        ofstream fTrips(TRIPS_PASS_FILE);
        vector<Trip> trips = pqToVec(schedulePQ);
        for (int i = 0; i < (int)trips.size(); i++) {
            const Trip& t = trips[i];
            fTrips << "[TRIP] " << t.getTripId() << ';' << t.getDate() << ';'
                   << t.getDepHour() << ';' << t.getDepMin() << ';' << t.getDirection() << ';'
                   << t.getBusModel() << ';' << t.getBusPlate() << ';' << t.getCapacity() << ';'
                   << formatFloat(t.getPrice(), 2) << ';' << t.getDateKey() << "\n";
            const vector<Passenger>& pass = t.getPassengers();
            for (int j = 0; j < (int)pass.size(); j++) {
                fTrips << "[PASS] " << pass[j].getFullName() << ';' << pass[j].getPhone() << ';'
                       << pass[j].getPassport() << ';' << pass[j].getSeatNumber() << ';'
                       << formatFloat(pass[j].getPaidPrice(), 2) << "\n";
            }
        }

        ofstream fOps(OPERATIONS_FILE);
        vector<Operation> ops = stackToVec(opStack);
        for (int i = (int)ops.size() - 1; i >= 0; i--) {
            fOps << ops[i].getOpId() << ';' << ops[i].getOpType() << ';' << ops[i].getTripId() << ';'
                 << ops[i].getDirection() << ';' << ops[i].getTripDateTime() << ';'
                 << ops[i].getClientName() << ';' << ops[i].getPhone() << ';'
                 << ops[i].getSeatNumber() << ';' << formatFloat(ops[i].getAmount(), 2) << ';'
                 << ops[i].getOpDate() << "\n";
        }

        ofstream fWait(WAITLIST_FILE);
        vector<WaitlistEntry> waits = queueToVec(waitQueue);
        for (int i = 0; i < (int)waits.size(); i++) {
            fWait << waits[i].getWaitId() << ';' << waits[i].getTripId() << ';'
                  << waits[i].getDirection() << ';' << waits[i].getTripDateTime() << ';'
                  << waits[i].getClientName() << ';' << waits[i].getPhone() << ';'
                  << waits[i].getPassport() << "\n";
        }
    }

    void AgencySystem::menuBookingAndCancel() {
        int ch = -1;
        while (ch != 0) {
            cout << "\n==============================================================\n"
                 << "   1. ОФОРМЛЕНИЕ ЗАКАЗОВ И ОТКАЗОВ ПАССАЖИРОВ\n"
                 << "==============================================================\n"
                 << "1. Оформить заказ билета на рейс (или встать в queue при нехватке мест)\n"
                 << "2. Оформить отказ от поездки (автоперевод первого из queue!)\n"
                 << "3. Просмотр и сортировка пассажиров конкретного рейса\n"
                 << "4. Отменить последнюю операцию заказа (stack.pop)\n"
                 << "0. Назад в главное меню\n"
                 << "--------------------------------------------------------------\n";
            ch = readInt("Ваш выбор: ", 0, 4);
            if (cin.eof()) return;

            if (ch == 1) {
                if (schedulePQ.empty()) { cout << "Расписание пусто.\n"; continue; }
                printTrips(cout, 12);
                int tId = readInt("Введите ID рейса (0 - назад): ", 0, 999999);
                if (tId == 0) continue;

                Trip tr;
                if (!findTripById(tId, tr)) { cout << "Рейс №" << tId << " не найден!\n"; continue; }

                string name, phone, pass;
                if (!readStrOrBack("ФИО клиента (0 - назад): ", name)) continue;
                if (!readStrOrBack("Телефон (0 - назад): ", phone)) continue;
                if (!readStrOrBack("Паспорт (0 - назад): ", pass)) continue;

                if (tr.isFull()) {
                    cout << "\nВНИМАНИЕ: Рейс №" << tId << " (" << tr.getDateTimeStr()
                         << ") полностью забит (" << tr.getBookedCount() << "/" << tr.getCapacity() << ")!\n";
                    int joinQ = readInt("Поставить клиента в очередь ожидания (queue)? (1 - Да, 0 - Назад): ", 0, 1);
                    if (joinQ == 1) {
                        int wId = nextWaitId++;
                        waitQueue.push(WaitlistEntry(wId, tId, tr.getDirection(), tr.getDateTimeStr(), name, phone, pass));
                        cout << "Клиент поставлен в лист ожидания под №" << wId << "!\n";
                    }
                } else {
                    int seat = tr.findFreeSeat();
                    tr.addPassenger(Passenger(name, phone, pass, seat, tr.getPrice()));
                    updateTripInPQ(tr);
                    opStack.push(Operation(nextOpId++, "Заказ", tId, tr.getDirection(), tr.getDateTimeStr(),
                        name, phone, seat, tr.getPrice(), currentDateStr()));
                    cout << "Заказ оформлен! Место №" << seat << ", к оплате "
                         << formatFloat(tr.getPrice(), 2) << " BYN. Операция записана в stack.\n";
                }
            } else if (ch == 2) {
                if (schedulePQ.empty()) { cout << "Расписание пусто.\n"; continue; }
                printTrips(cout, 12);
                int tId = readInt("Введите ID рейса для отказа (0 - назад): ", 0, 999999);
                if (tId == 0) continue;

                Trip tr;
                if (!findTripById(tId, tr)) { cout << "Рейс не найден!\n"; continue; }
                printTripPassengers(tId);
                if (tr.getBookedCount() == 0) continue;

                int mode = readInt("Удалить по: 1. Номеру места  2. Паспорту  0. Назад: ", 0, 2);
                if (mode == 0) continue;
                int seatNum = 0;
                string passKey;
                if (mode == 1) {
                    seatNum = readInt("Номер места (0 - назад): ", 0, tr.getCapacity());
                    if (seatNum == 0) continue;
                } else {
                    if (!readStrOrBack("Паспорт пассажира (0 - назад): ", passKey)) continue;
                }

                Passenger removed;
                if (!tr.removePassengerByPassportOrSeat(passKey, seatNum, removed)) {
                    cout << "Пассажир не найден на этом рейсе!\n";
                    continue;
                }

                opStack.push(Operation(nextOpId++, "Отказ", tId, tr.getDirection(), tr.getDateTimeStr(),
                    removed.getFullName(), removed.getPhone(), removed.getSeatNumber(),
                    removed.getPaidPrice(), currentDateStr()));
                cout << "Отказ оформлен! Пассажир " << removed.getFullName()
                     << " снят с места №" << removed.getSeatNumber() << ".\n";

                WaitlistEntry waiter;
                if (popFirstWaiterForTrip(tId, waiter)) {
                    int freeSeat = removed.getSeatNumber();
                    tr.addPassenger(Passenger(waiter.getClientName(), waiter.getPhone(),
                        waiter.getPassport(), freeSeat, tr.getPrice()));
                    opStack.push(Operation(nextOpId++, "Из очереди", tId, tr.getDirection(),
                        tr.getDateTimeStr(), waiter.getClientName(), waiter.getPhone(),
                        freeSeat, tr.getPrice(), currentDateStr()));
                    cout << "АВТОПЕРЕВОД ИЗ ОЧЕРЕДИ (queue -> рейс): клиент " << waiter.getClientName()
                         << " (" << waiter.getPhone() << ") зачислен на освободившееся место №" << freeSeat << "!\n";
                }
                updateTripInPQ(tr);
            } else if (ch == 3) {
                printTrips(cout, 12);
                int tId = readInt("Введите ID рейса (0 - назад): ", 0, 999999);
                if (tId != 0) manageTripPassengers(tId);
            } else if (ch == 4) {
                if (opStack.empty()) { cout << "Стек операций пуст!\n"; continue; }
                Operation topOp = opStack.top();
                if (topOp.getOpType() != "Заказ" && topOp.getOpType() != "Из очереди") {
                    cout << "Последняя операция — «Отказ» (№" << topOp.getOpId() << "). Отмена через pop недоступна для отказа.\n";
                    continue;
                }
                Trip tr;
                if (findTripById(topOp.getTripId(), tr)) {
                    Passenger dummy;
                    tr.removePassengerByPassportOrSeat("", topOp.getSeatNumber(), dummy);
                    updateTripInPQ(tr);
                }
                opStack.pop();
                cout << "Последний заказ №" << topOp.getOpId() << " (" << topOp.getClientName()
                     << ", рейс №" << topOp.getTripId() << ") отменен (stack.pop)!\n";
            }
            saveToFiles();
        }
    }

    void AgencySystem::menuBusPark() {
        int ch = -1;
        while (ch != 0) {
            cout << "\n==============================================================\n"
                 << "   5. УПРАВЛЕНИЕ АВТОПАРКОМ (" << busPark.size() << " ед.)\n"
                 << "==============================================================\n"
                 << "1. Просмотр всех автобусов автопарка\n"
                 << "2. Добавить новый автобус в автопарк\n"
                 << "3. Удалить автобус из автопарка\n"
                 << "0. Назад в главное меню\n"
                 << "--------------------------------------------------------------\n";
            ch = readInt("Ваш выбор: ", 0, 3);
            if (cin.eof()) return;

            if (ch == 1) {
                printBuses(cout);
            } else if (ch == 2) {
                string model, plate;
                if (!readStrOrBack("Модель автобуса (0 - назад): ", model)) continue;
                if (!readStrOrBack("Госномер (0 - назад): ", plate)) continue;
                int cap = readInt("Вместимость (5-60, 0 - назад): ", 0, 60);
                if (cap == 0) continue;
                if (cap < 5) { cout << "Вместимость должна быть не менее 5 мест!\n"; continue; }
                busPark.push_back(Bus(model, plate, cap));
                cout << "Автобус " << model << " (" << plate << ") добавлен в автопарк!\n";
            } else if (ch == 3) {
                if (busPark.empty()) { cout << "Автопарк пуст!\n"; continue; }
                printBuses(cout);
                int idx = readInt("Введите номер автобуса для удаления (1-" + to_string(busPark.size()) + ", 0 - назад): ", 0, (int)busPark.size());
                if (idx == 0) continue;
                cout << "Автобус " << busPark[idx - 1].getModel() << " (" << busPark[idx - 1].getPlateNumber() << ") удален из автопарка.\n";
                busPark.erase(busPark.begin() + (idx - 1));
            }
            saveToFiles();
        }
    }

    void AgencySystem::menuReports() {
        int ch = -1;
        while (ch != 0) {
            cout << "\n==============================================================\n"
                 << "   6. ОТЧЕТЫ И АДМИНИСТРИРОВАНИЕ БАЗЫ\n"
                 << "==============================================================\n"
                 << "1. Демонстрация swap() для очереди ожидания\n"
                 << "2. Полный сводный отчет агентства (экран + lab5_full_report.txt)\n"
                 << "3. Сбросить расписание на 2 недели (56 рейсов) к начальному\n"
                 << "0. Назад в главное меню\n"
                 << "--------------------------------------------------------------\n";
            ch = readInt("Ваш выбор: ", 0, 3);
            if (cin.eof()) return;

            if (ch == 1) {
                queue<WaitlistEntry> reserveQ;
                reserveQ.push(WaitlistEntry(901, 101, "Минск -> Витебск", currentDateStr() + " 08:00",
                    "Резервный Клиент", "+375290001122", "RR1122334"));
                cout << "\nДо swap() в очереди ожидания: " << waitQueue.size() << " чел.\n";
                waitQueue.swap(reserveQ);
                cout << "После waitQueue.swap(reserveQ):\n";
                printWaitlist(cout);
                if (readInt("Вернуть исходную очередь обратно? (1 - Да, 0 - Назад/оставить): ", 0, 1) == 1) {
                    swap(waitQueue, reserveQ);
                    cout << "Исходная очередь восстановлена.\n";
                }
                saveToFiles();
            } else if (ch == 2) {
                ofstream fout("lab5_full_report.txt");
                cout << "\n>>> 1. АВТОПАРК <<<\n";
                fout << ">>> 1. АВТОПАРК <<<\n";
                printBuses(cout); printBuses(fout);

                cout << "\n>>> 2. РАСПИСАНИЕ РЕЙСОВ (ближайшие 12 из " << schedulePQ.size() << ") <<<\n";
                printTrips(cout, 12);
                fout << "\n>>> 2. ПОЛНОЕ РАСПИСАНИЕ РЕЙСОВ (priority_queue) <<<\n";
                printTrips(fout, 0);

                cout << "\n>>> 3. ЛИСТ ОЖИДАНИЯ (queue) <<<\n";
                fout << "\n>>> 3. ЛИСТ ОЖИДАНИЯ (queue) <<<\n";
                printWaitlist(cout); printWaitlist(fout);

                cout << "\n>>> 4. ЖУРНАЛ ОПЕРАЦИЙ (stack) <<<\n";
                fout << "\n>>> 4. ЖУРНАЛ ОПЕРАЦИЙ (stack) <<<\n";
                printOperations(cout); printOperations(fout);

                vector<Trip> trips = pqToVec(schedulePQ);
                int totalBooked = 0, totalCap = 0;
                float totalRev = 0.0f;
                for (int i = 0; i < (int)trips.size(); i++) {
                    totalBooked += trips[i].getBookedCount();
                    totalCap += trips[i].getCapacity();
                    totalRev += trips[i].getRevenue();
                }

                string summary = "\nИТОГО ПО АГЕНТСТВУ: автобусов = " + to_string(busPark.size())
                    + " | рейсов = " + to_string(trips.size())
                    + " | занято мест = " + to_string(totalBooked) + "/" + to_string(totalCap)
                    + " | ожидают в очереди = " + to_string(waitQueue.size())
                    + " | операций = " + to_string(opStack.size())
                    + " | сумма броней = " + formatFloat(totalRev, 2) + " BYN\n";
                cout << summary;
                fout << summary;
                cout << "Полный отчет сохранен в файл lab5_full_report.txt!\n";
            } else if (ch == 3) {
                initTwoWeekSchedule();
                saveToFiles();
                cout << "База сброшена: 5 автобусов и 56 рейсов (14 дней по 4 рейса в день).\n";
            }
        }
    }

    void AgencySystem::run() {
        loadFromFiles();
        int ch = -1;
        while (ch != 0) {
            cout << "\n==============================================================\n"
                 << "   АГЕНТСТВО ПАССАЖИРСКИХ ПЕРЕВОЗОК: МИНСК <-> ВИТЕБСК\n"
                 << "   Рейсов: " << schedulePQ.size()
                 << " | В очереди: " << waitQueue.size()
                 << " | Операций: " << opStack.size()
                 << " | Автобусов: " << busPark.size() << "\n"
                 << "==============================================================\n"
                 << "1. Оформление заказа / отказа пассажира (работа администратора)\n"
                 << "2. Расписание рейсов (priority_queue) и пассажиры рейса\n"
                 << "3. Лист ожидания на забитые рейсы (queue)\n"
                 << "4. Журнал операций: заказы и отказы (stack)\n"
                 << "5. Автопарк (просмотр, добавление, удаление автобусов)\n"
                 << "6. Отчеты, swap() и сброс базы\n"
                 << "0. Выход из программы\n"
                 << "--------------------------------------------------------------\n";
            ch = readInt("Ваш выбор: ", 0, 6);
            if (cin.eof()) break;

            if (ch == 1) menuBookingAndCancel();
            else if (ch == 2) menuSchedulePQ();
            else if (ch == 3) menuWaitlistQueue();
            else if (ch == 4) menuOperationsStack();
            else if (ch == 5) menuBusPark();
            else if (ch == 6) menuReports();
            else if (ch == 0) saveToFiles();
        }
    }

}

void lab5() {
    system("cls");
    Lab5::AgencySystem app;
    app.run();
}
