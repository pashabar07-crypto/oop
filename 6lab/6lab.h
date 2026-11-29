#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

extern void lab6();

namespace Lab6 {

    string pad(const string& s, int width);
    string formatFloat(float val, int decimals);
    int readInt(const string& prompt, int minVal, int maxVal);
    float readFloat(const string& prompt, float minVal, float maxVal);
    string readStr(const string& prompt);
    bool readStrOrBack(const string& prompt, string& out);

    enum VehicleType { VEH_MINIBUS = 1, VEH_CITYBUS = 2, VEH_COACH = 3 };

    class Vehicle {
    protected:
        int id;
        string model;
        string plate;
        int capacity;
    public:
        Vehicle(int id = 0, const string& model = "", const string& plate = "", int capacity = 0)
            : id(id), model(model), plate(plate), capacity(capacity) {}
        virtual ~Vehicle() {}

        int getId() const { return id; }
        string getModel() const { return model; }
        void setModel(const string& m) { model = m; }
        string getPlate() const { return plate; }
        void setPlate(const string& p) { plate = p; }
        int getCapacity() const { return capacity; }
        void setCapacity(int c) { capacity = c; }
        virtual string getKindName() const = 0;
        virtual void printRow(ostream& out) const;
    };

    class Minibus : public Vehicle {
    public:
        Minibus(int id = 0, const string& plate = "1245 AB-7")
            : Vehicle(id, "Mercedes Sprinter", plate, 15) {}
        string getKindName() const override { return "Микроавтобус"; }
    };

    class CityBus : public Vehicle {
    public:
        CityBus(int id = 0, const string& plate = "3311 OP-7")
            : Vehicle(id, "МАЗ-203", plate, 32) {}
        string getKindName() const override { return "Пригородный"; }
    };

    class CoachBus : public Vehicle {
    public:
        CoachBus(int id = 0, const string& plate = "8890 KE-7")
            : Vehicle(id, "MAN Lion's Coach", plate, 48) {}
        string getKindName() const override { return "Туристический"; }
    };

    Vehicle* makeVehicle(VehicleType type, int id, const string& plate);

    class RouteBase;
    typedef RouteBase* (*RouteFactory)();

    struct RouteTypeEntry {
        int typeId;
        string typeName;
        RouteFactory factory;
    };

    class RouteBase {
    protected:
        int id;
        string fromCity;
        string toCity;
        float distance;
        float baseFare;
    public:
        RouteBase(const string& from = "Минск", const string& to = "Витебск", float dist = 290.0f, float fare = 25.0f)
            : id(0), fromCity(from), toCity(to), distance(dist), baseFare(fare) {}
        virtual ~RouteBase() {}

        int getId() const { return id; }
        void setId(int newId) { id = newId; }
        string getFromCity() const { return fromCity; }
        void setFromCity(const string& c) { fromCity = c; }
        string getToCity() const { return toCity; }
        void setToCity(const string& c) { toCity = c; }
        string getDirection() const { return fromCity + " -> " + toCity; }
        float getDistance() const { return distance; }
        void setDistance(float d) { distance = d; }
        float getBaseFare() const { return baseFare; }
        void setBaseFare(float f) { baseFare = f; }
        virtual string getRouteKind() const = 0;
        virtual void printRow(ostream& out) const;

        static vector<RouteTypeEntry>& getRegistry();
        static void registerRouteType(const string& name, RouteFactory fn);
        static RouteBase* createRoute(int typeId);
    };

    class ExpressRoute : public RouteBase {
    public:
        ExpressRoute() : RouteBase("Минск", "Витебск", 290.0f, 30.0f) {}
        string getRouteKind() const override { return "Экспресс"; }
        static RouteBase* makeRoute() { return new ExpressRoute(); }
        static void Register() { registerRouteType("Экспресс (без остановок)", ExpressRoute::makeRoute); }
    };

    class RegionalRoute : public RouteBase {
    public:
        RegionalRoute() : RouteBase("Минск", "Брест", 348.0f, 35.0f) {}
        string getRouteKind() const override { return "Региональный"; }
        static RouteBase* makeRoute() { return new RegionalRoute(); }
        static void Register() { registerRouteType("Региональный (с остановками)", RegionalRoute::makeRoute); }
    };

    class NightRoute : public RouteBase {
    public:
        NightRoute() : RouteBase("Минск", "Гомель", 312.0f, 27.0f) {}
        string getRouteKind() const override { return "Ночной"; }
        static RouteBase* makeRoute() { return new NightRoute(); }
        static void Register() { registerRouteType("Ночной рейс", NightRoute::makeRoute); }
    };

    enum TripStatus { TRIP_PLANNED = 0, TRIP_COMPLETED = 1 };

    class Trip {
    protected:
        int id;
        int routeId;
        int vehicleId;
        string direction;
        string depDate;
        string depTime;
        float price;
        TripStatus status;
    public:
        Trip(int id = 0, int routeId = 0, int vehicleId = 0, const string& dir = "",
             const string& date = "29.11.2026", const string& time = "08:00",
             float price = 25.0f, TripStatus status = TRIP_PLANNED)
            : id(id), routeId(routeId), vehicleId(vehicleId), direction(dir),
              depDate(date), depTime(time), price(price), status(status) {}
        virtual ~Trip() {}

        int getId() const { return id; }
        void setId(int newId) { id = newId; }
        int getRouteId() const { return routeId; }
        void setRouteId(int rId) { routeId = rId; }
        int getVehicleId() const { return vehicleId; }
        void setVehicleId(int vId) { vehicleId = vId; }
        string getDirection() const { return direction; }
        void setDirection(const string& d) { direction = d; }
        string getDepDate() const { return depDate; }
        void setDepDate(const string& dt) { depDate = dt; }
        string getDepTime() const { return depTime; }
        void setDepTime(const string& t) { depTime = t; }
        float getPrice() const { return price; }
        void setPrice(float p) { price = p; }
        TripStatus getStatus() const { return status; }
        void setStatus(TripStatus s) { status = s; }
        string getStatusName() const { return status == TRIP_COMPLETED ? "Выполнен" : "Запланирован"; }
        virtual string getScheduleKind() const = 0;
        virtual Trip* clone() const = 0;
        void printRow(ostream& out, const string& busPlate, int soldSeats, int maxSeats) const;
    };

    class WeekdayTrip : public Trip {
    public:
        WeekdayTrip(int id = 0, int routeId = 0, int vehicleId = 0, const string& dir = "Минск -> Витебск",
                    const string& date = "28.11.2026", const string& time = "08:00",
                    float price = 30.0f, TripStatus status = TRIP_PLANNED)
            : Trip(id, routeId, vehicleId, dir, date, time, price, status) {}
        string getScheduleKind() const override { return "Будний день"; }
        WeekdayTrip* clone() const override { return new WeekdayTrip(*this); }
    };

    class WeekendTrip : public Trip {
    public:
        WeekendTrip(int id = 0, int routeId = 0, int vehicleId = 0, const string& dir = "Минск -> Брест",
                    const string& date = "28.11.2026", const string& time = "11:30",
                    float price = 35.0f, TripStatus status = TRIP_PLANNED)
            : Trip(id, routeId, vehicleId, dir, date, time, price, status) {}
        string getScheduleKind() const override { return "Выходной"; }
        WeekendTrip* clone() const override { return new WeekendTrip(*this); }
    };

    class HolidayTrip : public Trip {
    public:
        HolidayTrip(int id = 0, int routeId = 0, int vehicleId = 0, const string& dir = "Минск -> Гомель",
                    const string& date = "29.11.2026", const string& time = "22:15",
                    float price = 27.0f, TripStatus status = TRIP_PLANNED)
            : Trip(id, routeId, vehicleId, dir, date, time, price, status) {}
        string getScheduleKind() const override { return "Праздничный"; }
        HolidayTrip* clone() const override { return new HolidayTrip(*this); }
    };

    enum TicketKind { TKT_REGULAR = 1, TKT_DISCOUNT = 2, TKT_VIP = 3 };

    class TicketSpec {
    public:
        int id;
        int tripId;
        string passengerName;
        string route;
        float basePrice;
        TicketSpec(int id = 0, int tripId = 0, const string& name = "", const string& route = "", float basePrice = 25.0f)
            : id(id), tripId(tripId), passengerName(name), route(route), basePrice(basePrice) {}
        virtual ~TicketSpec() {}
        virtual TicketKind ticketKind() const = 0;
    };

    class RegularTicketSpec : public TicketSpec {
    public:
        int seatNumber;
        RegularTicketSpec(int id, int tripId, const string& name, const string& route, float basePrice, int seat)
            : TicketSpec(id, tripId, name, route, basePrice), seatNumber(seat) {}
        TicketKind ticketKind() const override { return TKT_REGULAR; }
    };

    class DiscountTicketSpec : public TicketSpec {
    public:
        int discountPercent;
        string docNumber;
        DiscountTicketSpec(int id, int tripId, const string& name, const string& route, float basePrice, int disc, const string& doc)
            : TicketSpec(id, tripId, name, route, basePrice), discountPercent(disc), docNumber(doc) {}
        TicketKind ticketKind() const override { return TKT_DISCOUNT; }
    };

    class VipTicketSpec : public TicketSpec {
    public:
        bool extraLuggage;
        VipTicketSpec(int id, int tripId, const string& name, const string& route, float basePrice, bool luggage)
            : TicketSpec(id, tripId, name, route, basePrice), extraLuggage(luggage) {}
        TicketKind ticketKind() const override { return TKT_VIP; }
    };

    class TicketBase {
    protected:
        int id;
        int tripId;
        string passengerName;
        string route;
        float finalPrice;
    public:
        TicketBase(int id = 0, int tripId = 0, const string& name = "", const string& route = "", float price = 0.0f)
            : id(id), tripId(tripId), passengerName(name), route(route), finalPrice(price) {}
        virtual ~TicketBase() {}

        int getId() const { return id; }
        int getTripId() const { return tripId; }
        void setTripId(int tId) { tripId = tId; }
        string getPassengerName() const { return passengerName; }
        void setPassengerName(const string& n) { passengerName = n; }
        string getRoute() const { return route; }
        void setRoute(const string& r) { route = r; }
        float getFinalPrice() const { return finalPrice; }
        void setFinalPrice(float p) { finalPrice = p; }
        virtual string getCategory() const = 0;
        virtual string getDetails() const = 0;
        virtual void printRow(ostream& out) const;
    };

    class RegularTicket : public TicketBase {
    private:
        int seatNumber;
    public:
        RegularTicket(const RegularTicketSpec* spec);
        string getCategory() const override { return "Обычный"; }
        string getDetails() const override { return "Место №" + to_string(seatNumber); }
    };

    class DiscountTicket : public TicketBase {
    private:
        int discountPercent;
        string docNumber;
    public:
        DiscountTicket(const DiscountTicketSpec* spec);
        string getCategory() const override { return "Льготный"; }
        string getDetails() const override { return "-" + to_string(discountPercent) + "% (" + docNumber + ")"; }
    };

    class VipTicket : public TicketBase {
    private:
        bool extraLuggage;
    public:
        VipTicket(const VipTicketSpec* spec);
        string getCategory() const override { return "VIP"; }
        string getDetails() const override { return extraLuggage ? "С багажом (+5 BYN)" : "Без доп. багажа"; }
    };

    TicketBase* makeTicket(const TicketSpec* spec);

    class BoardingSheet {
    protected:
        int docId;
        int tripId;
        string terminalCity;
        int platform;
    public:
        BoardingSheet(int id = 0, int tripId = 0, const string& city = "", int platform = 1)
            : docId(id), tripId(tripId), terminalCity(city), platform(platform) {}
        virtual ~BoardingSheet() {}

        int getDocId() const { return docId; }
        void setDocId(int id) { docId = id; }
        int getTripId() const { return tripId; }
        void setTripId(int tId) { tripId = tId; }
        string getTerminalCity() const { return terminalCity; }
        void setTerminalCity(const string& c) { terminalCity = c; }
        int getPlatform() const { return platform; }
        void setPlatform(int p) { platform = p; }
        virtual string getPassType() const = 0;
        virtual string getAccessRule() const = 0;
    };

    class StandardBoardingSheet : public BoardingSheet {
    public:
        StandardBoardingSheet(int tripId = 0, const string& city = "", int platform = 1)
            : BoardingSheet(0, tripId, city, platform) {}
        string getPassType() const override { return "Общая ведомость"; }
        string getAccessRule() const override { return "Обычная посадка"; }
    };

    class VipBoardingSheet : public BoardingSheet {
    public:
        VipBoardingSheet(int tripId = 0, const string& city = "", int platform = 1)
            : BoardingSheet(0, tripId, city, platform) {}
        string getPassType() const override { return "VIP-ведомость"; }
        string getAccessRule() const override { return "Приоритет + VIP-зал"; }
    };

    class ExpressBoardingSheet : public BoardingSheet {
    public:
        ExpressBoardingSheet(int tripId = 0, const string& city = "", int platform = 1)
            : BoardingSheet(0, tripId, city, platform) {}
        string getPassType() const override { return "Экспресс-талон"; }
        string getAccessRule() const override { return "Быстрая без багажа"; }
    };

    class DispatchPoint {
    protected:
        int id;
        int tripId;
        string city;
        int platform;
    public:
        DispatchPoint(int id = 0, int tripId = 0, const string& city = "Минск", int platform = 1)
            : id(id), tripId(tripId), city(city), platform(platform) {}
        virtual ~DispatchPoint() {}

        int getId() const { return id; }
        int getTripId() const { return tripId; }
        void setTripId(int tId) { tripId = tId; }
        string getCity() const { return city; }
        void setCity(const string& c) { city = c; }
        int getPlatform() const { return platform; }
        void setPlatform(int p) { platform = p; }
        virtual string getTerminalName() const = 0;
        virtual BoardingSheet* createBoardingSheet() const = 0;
        void printRow(ostream& out, const BoardingSheet* doc, int paxCount) const;
    };

    class StandardDispatch : public DispatchPoint {
    public:
        StandardDispatch(int id = 0, int tripId = 0, const string& city = "Минск", int platform = 2)
            : DispatchPoint(id, tripId, city, platform) {}
        string getTerminalName() const override { return "Обычный перрон"; }
        StandardBoardingSheet* createBoardingSheet() const override { return new StandardBoardingSheet(tripId, city, platform); }
    };

    class VipDispatch : public DispatchPoint {
    public:
        VipDispatch(int id = 0, int tripId = 0, const string& city = "Минск", int platform = 1)
            : DispatchPoint(id, tripId, city, platform) {}
        string getTerminalName() const override { return "VIP-терминал"; }
        VipBoardingSheet* createBoardingSheet() const override { return new VipBoardingSheet(tripId, city, platform); }
    };

    class ExpressDispatch : public DispatchPoint {
    public:
        ExpressDispatch(int id = 0, int tripId = 0, const string& city = "Витебск", int platform = 4)
            : DispatchPoint(id, tripId, city, platform) {}
        string getTerminalName() const override { return "Экспресс-перрон"; }
        ExpressBoardingSheet* createBoardingSheet() const override { return new ExpressBoardingSheet(tripId, city, platform); }
    };

    struct DispatchPair {
        DispatchPoint* terminal;
        BoardingSheet* sheet;
    };

    class TransportSystemApp {
    private:
        vector<Vehicle*> vehicles;
        vector<RouteBase*> routes;
        vector<Trip*> trips;
        vector<TicketBase*> tickets;
        vector<DispatchPair> dispatches;

        int nextVehicleId;
        int nextRouteId;
        int nextTripId;
        int nextTicketId;
        int nextDispatchId;

        Vehicle* findVehicleById(int id) const;
        RouteBase* findRouteById(int id) const;
        Trip* findTripById(int id) const;
        int countTripTickets(int tripId) const;
        float calcTripRevenue(int tripId) const;
        bool hasVehicleTrips(int vehicleId) const;
        bool hasRouteTrips(int routeId) const;
        bool hasTripDependencies(int tripId) const;

        void printVehicles(ostream& out) const;
        void printRoutes(ostream& out) const;
        void printTrips(ostream& out) const;
        void printTickets(ostream& out) const;
        void printDispatches(ostream& out) const;
        void printCompletedTripsSummary(ostream& out) const;
        void printTripDetailedReport(ostream& out, int tripId) const;

    public:
        TransportSystemApp();
        ~TransportSystemApp();

        void initDefaultObjects();
        void saveFullReportToFile(const string& fileName) const;

        void menuVehicles();
        void menuRoutes();
        void menuTrips();
        void menuTickets();
        void menuDispatches();
        void menuReports();

        void run();
    };

}
