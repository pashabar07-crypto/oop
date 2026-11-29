#include "6lab.h"
#include <cstdlib>

using namespace std;

namespace Lab6 {

    TransportSystemApp::TransportSystemApp() {
        nextVehicleId = 101;
        nextRouteId = 201;
        nextTripId = 301;
        nextTicketId = 401;
        nextDispatchId = 501;

        ExpressRoute::Register();
        RegionalRoute::Register();
        NightRoute::Register();
    }

    TransportSystemApp::~TransportSystemApp() {
        for (int i = 0; i < (int)vehicles.size(); i++) delete vehicles[i];
        for (int i = 0; i < (int)routes.size(); i++) delete routes[i];
        for (int i = 0; i < (int)trips.size(); i++) delete trips[i];
        for (int i = 0; i < (int)tickets.size(); i++) delete tickets[i];
        for (int i = 0; i < (int)dispatches.size(); i++) {
            delete dispatches[i].sheet;
            delete dispatches[i].terminal;
        }
    }

    void TransportSystemApp::initDefaultObjects() {
        vehicles.push_back(makeVehicle(VEH_MINIBUS, nextVehicleId++, "1245 AB-7"));
        vehicles.push_back(makeVehicle(VEH_CITYBUS, nextVehicleId++, "3311 OP-7"));
        vehicles.push_back(makeVehicle(VEH_COACH,   nextVehicleId++, "8890 KE-7"));

        for (int i = 0; i < 3; i++) {
            RouteBase* r = RouteBase::createRoute(i);
            if (r) {
                r->setId(nextRouteId++);
                routes.push_back(r);
            }
        }

        Trip* t1 = new WeekdayTrip(nextTripId++, 201, 101, "Минск -> Витебск", "28.11.2026", "08:00", 30.00f, TRIP_COMPLETED);
        Trip* t2 = new WeekendTrip(nextTripId++, 202, 103, "Минск -> Брест",   "28.11.2026", "11:30", 35.00f, TRIP_COMPLETED);
        Trip* t3 = new HolidayTrip(nextTripId++, 203, 102, "Минск -> Гомель",  "29.11.2026", "22:15", 27.00f, TRIP_PLANNED);
        Trip* t4 = t1->clone();
        t4->setId(nextTripId++);
        t4->setDepDate("29.11.2026");
        t4->setDepTime("18:30");
        t4->setStatus(TRIP_PLANNED);

        trips.push_back(t1);
        trips.push_back(t2);
        trips.push_back(t3);
        trips.push_back(t4);

        RegularTicketSpec  s1(nextTicketId++, 301, "Иванов И.И.",   "Минск -> Витебск", 30.00f, 4);
        DiscountTicketSpec s2(nextTicketId++, 301, "Петрова Е.С.",  "Минск -> Витебск", 30.00f, 50, "СТ-4412");
        VipTicketSpec      s3(nextTicketId++, 302, "Козлов Д.С.",   "Минск -> Брест",   35.00f, true);
        RegularTicketSpec  s4(nextTicketId++, 302, "Смирнова А.О.", "Минск -> Брест",   35.00f, 12);
        DiscountTicketSpec s5(nextTicketId++, 303, "Волков Н.А.",   "Минск -> Гомель",  27.00f, 25, "ПН-1089");
        tickets.push_back(makeTicket(&s1));
        tickets.push_back(makeTicket(&s2));
        tickets.push_back(makeTicket(&s3));
        tickets.push_back(makeTicket(&s4));
        tickets.push_back(makeTicket(&s5));

        DispatchPoint* d1 = new ExpressDispatch(nextDispatchId++,  301, "Минск", 4);
        DispatchPoint* d2 = new VipDispatch(nextDispatchId++,      302, "Минск", 1);
        DispatchPoint* d3 = new StandardDispatch(nextDispatchId++, 303, "Минск", 2);
        DispatchPoint* arrD[3] = { d1, d2, d3 };
        for (int i = 0; i < 3; i++) {
            BoardingSheet* sheet = arrD[i]->createBoardingSheet();
            sheet->setDocId(arrD[i]->getId());
            dispatches.push_back({ arrD[i], sheet });
        }
    }

    void TransportSystemApp::saveFullReportToFile(const string& fileName) const {
        ofstream fout(fileName);
        fout << "=== ОТЧЕТ СИСТЕМЫ УЧЕТА ПАССАЖИРСКИХ ПЕРЕВОЗОК ===\n";
        printCompletedTripsSummary(fout);
        fout << "\n1. АВТОПАРК (подвижной состав):\n";
        printVehicles(fout);
        fout << "\n2. СПРАВОЧНИК МАРШРУТОВ:\n";
        printRoutes(fout);
        fout << "\n3. РАСПИСАНИЕ И ВЫПОЛНЕННЫЕ РЕЙСЫ:\n";
        printTrips(fout);
        fout << "\n4. УЧЕТ ПРОДАННЫХ БИЛЕТОВ:\n";
        printTickets(fout);
        fout << "\n5. ПОСАДОЧНЫЕ ВЕДОМОСТИ ДИСПЕТЧЕРСКИХ ПУНКТОВ:\n";
        printDispatches(fout);
    }

    void TransportSystemApp::run() {
        initDefaultObjects();
        int ch = -1;
        while (ch != 0) {
            cout << "\n==============================================================\n"
                 << "   СИСТЕМА УЧЕТА ПАССАЖИРСКИХ ПЕРЕВОЗОК\n"
                 << "   Автобусы: " << vehicles.size()
                 << " | Маршруты: " << routes.size()
                 << " | Рейсы: " << trips.size()
                 << " | Билеты: " << tickets.size()
                 << " | Ведомости: " << dispatches.size() << "\n"
                 << "==============================================================\n"
                 << "1. Автопарк (учет транспортных средств)\n"
                 << "2. Справочник маршрутов\n"
                 << "3. Рейсы и расписание (создание, клонирование, статус)\n"
                 << "4. Учет и продажа билетов\n"
                 << "5. Диспетчерские пункты и посадочные ведомости\n"
                 << "6. Отчетность по проведенным перевозкам (экран и файл)\n"
                 << "0. Выход из программы\n"
                 << "--------------------------------------------------------------\n";
            ch = readInt("Ваш выбор: ", 0, 6);
            if (cin.eof()) break;

            if (ch == 1) menuVehicles();
            else if (ch == 2) menuRoutes();
            else if (ch == 3) menuTrips();
            else if (ch == 4) menuTickets();
            else if (ch == 5) menuDispatches();
            else if (ch == 6) menuReports();
        }
    }

}

void lab6() {
    system("cls");
    Lab6::TransportSystemApp app;
    app.run();
}
