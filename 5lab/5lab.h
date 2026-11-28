#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <functional>

using namespace std;

extern void lab5();

namespace Lab5 {

    string pad(const string& s, int width);
    string formatFloat(float val, int decimals);
    string formatTime(int h, int m);
    string currentDateStr();
    string datePlusDays(int daysOffset, int& outSortKey);
    int makeDateKey(const string& dateStr);
    void splitLine(const string& line, vector<string>& parts, int maxParts);

    int readInt(const string& prompt, int minVal, int maxVal);
    float readFloat(const string& prompt, float minVal, float maxVal);
    string readStr(const string& prompt);
    bool readStrOrBack(const string& prompt, string& out);

    class Bus {
    private:
        string model;
        string plateNumber;
        int capacity;
    public:
        Bus(const string& model = "", const string& plateNumber = "", int capacity = 15)
            : model(model), plateNumber(plateNumber), capacity(capacity) {}

        string getModel() const { return model; }
        string getPlateNumber() const { return plateNumber; }
        int getCapacity() const { return capacity; }

        friend ostream& operator<<(ostream& out, const Bus& b);
    };

    class Passenger {
    private:
        string fullName;
        string phone;
        string passport;
        int seatNumber;
        float paidPrice;
    public:
        Passenger(const string& fullName = "", const string& phone = "",
                  const string& passport = "", int seatNumber = 0, float paidPrice = 0.0f)
            : fullName(fullName), phone(phone), passport(passport),
              seatNumber(seatNumber), paidPrice(paidPrice) {}

        string getFullName() const { return fullName; }
        void setFullName(const string& n) { fullName = n; }
        string getPhone() const { return phone; }
        void setPhone(const string& p) { phone = p; }
        string getPassport() const { return passport; }
        void setPassport(const string& p) { passport = p; }
        int getSeatNumber() const { return seatNumber; }
        void setSeatNumber(int s) { seatNumber = s; }
        float getPaidPrice() const { return paidPrice; }
        void setPaidPrice(float p) { paidPrice = p; }

        friend ostream& operator<<(ostream& out, const Passenger& p);
    };

    class WaitlistEntry {
    private:
        int waitId;
        int tripId;
        string direction;
        string tripDateTime;
        string clientName;
        string phone;
        string passport;
    public:
        WaitlistEntry(int waitId = 0, int tripId = 0, const string& direction = "",
                      const string& tripDateTime = "", const string& clientName = "",
                      const string& phone = "", const string& passport = "")
            : waitId(waitId), tripId(tripId), direction(direction), tripDateTime(tripDateTime),
              clientName(clientName), phone(phone), passport(passport) {}

        int getWaitId() const { return waitId; }
        int getTripId() const { return tripId; }
        void setTripId(int id) { tripId = id; }
        string getDirection() const { return direction; }
        string getTripDateTime() const { return tripDateTime; }
        string getClientName() const { return clientName; }
        void setClientName(const string& n) { clientName = n; }
        string getPhone() const { return phone; }
        void setPhone(const string& p) { phone = p; }
        string getPassport() const { return passport; }
        void setPassport(const string& p) { passport = p; }

        friend ostream& operator<<(ostream& out, const WaitlistEntry& w);
        friend bool operator<(const WaitlistEntry& a, const WaitlistEntry& b) { return a.clientName < b.clientName; }
        friend bool operator>(const WaitlistEntry& a, const WaitlistEntry& b) { return a.clientName > b.clientName; }
    };

    class Operation {
    private:
        int opId;
        string opType;
        int tripId;
        string direction;
        string tripDateTime;
        string clientName;
        string phone;
        int seatNumber;
        float amount;
        string opDate;
    public:
        Operation(int opId = 0, const string& opType = "", int tripId = 0,
                  const string& direction = "", const string& tripDateTime = "",
                  const string& clientName = "", const string& phone = "",
                  int seatNumber = 0, float amount = 0.0f, const string& opDate = "")
            : opId(opId), opType(opType), tripId(tripId), direction(direction),
              tripDateTime(tripDateTime), clientName(clientName), phone(phone),
              seatNumber(seatNumber), amount(amount), opDate(opDate) {}

        int getOpId() const { return opId; }
        string getOpType() const { return opType; }
        int getTripId() const { return tripId; }
        string getDirection() const { return direction; }
        string getTripDateTime() const { return tripDateTime; }
        string getClientName() const { return clientName; }
        void setClientName(const string& n) { clientName = n; }
        string getPhone() const { return phone; }
        void setPhone(const string& p) { phone = p; }
        int getSeatNumber() const { return seatNumber; }
        float getAmount() const { return amount; }
        void setAmount(float a) { amount = a; }
        string getOpDate() const { return opDate; }

        friend ostream& operator<<(ostream& out, const Operation& op);
        friend bool operator<(const Operation& a, const Operation& b) { return a.amount < b.amount; }
        friend bool operator>(const Operation& a, const Operation& b) { return a.amount > b.amount; }
    };

    class Trip {
    private:
        int tripId;
        string date;
        int dateKey;
        int depHour;
        int depMin;
        string direction;
        string busModel;
        string busPlate;
        int capacity;
        float price;
        vector<Passenger> passengers;
    public:
        Trip(int tripId = 0, const string& date = "", int dateKey = 0,
             int depHour = 0, int depMin = 0, const string& direction = "",
             const string& busModel = "", const string& busPlate = "",
             int capacity = 15, float price = 25.0f)
            : tripId(tripId), date(date), dateKey(dateKey), depHour(depHour), depMin(depMin),
              direction(direction), busModel(busModel), busPlate(busPlate),
              capacity(capacity), price(price) {}

        int getTripId() const { return tripId; }
        string getDate() const { return date; }
        void setDate(const string& d) { date = d; dateKey = makeDateKey(d); }
        int getDateKey() const { return dateKey; }
        int getDepHour() const { return depHour; }
        int getDepMin() const { return depMin; }
        void setDepTime(int h, int m) { depHour = h; depMin = m; }
        string getDateTimeStr() const { return date + " " + formatTime(depHour, depMin); }
        string getDirection() const { return direction; }
        void setDirection(const string& d) { direction = d; }
        string getBusModel() const { return busModel; }
        void setBusModel(const string& m) { busModel = m; }
        string getBusPlate() const { return busPlate; }
        void setBusPlate(const string& p) { busPlate = p; }
        int getCapacity() const { return capacity; }
        void setCapacity(int c) { capacity = c; }
        float getPrice() const { return price; }
        void setPrice(float p) { price = p; }

        int getBookedCount() const { return (int)passengers.size(); }
        int getFreeSeats() const { int f = capacity - (int)passengers.size(); return f > 0 ? f : 0; }
        bool isFull() const { return (int)passengers.size() >= capacity; }
        const vector<Passenger>& getPassengers() const { return passengers; }

        int findFreeSeat() const;
        bool addPassenger(const Passenger& p);
        bool removePassengerByPassportOrSeat(const string& key, int seatNum, Passenger& removed);
        void sortPassengers(int mode);
        float getRevenue() const;

        friend ostream& operator<<(ostream& out, const Trip& t);
        friend bool operator<(const Trip& a, const Trip& b);
        friend bool operator>(const Trip& a, const Trip& b);
    };

    vector<WaitlistEntry> queueToVec(queue<WaitlistEntry> q);
    queue<WaitlistEntry> vecToQueue(const vector<WaitlistEntry>& v);
    vector<Operation> stackToVec(stack<Operation, vector<Operation>> s);
    stack<Operation, vector<Operation>> vecToStack(const vector<Operation>& v);
    vector<Trip> pqToVec(priority_queue<Trip> pq);
    priority_queue<Trip> vecToPq(const vector<Trip>& v);

    extern const string BUS_BORDER;
    extern const string PASS_BORDER;
    extern const string WAIT_BORDER;
    extern const string OP_BORDER;
    extern const string TRIP_BORDER;

    void printBusHeader(ostream& out);
    void printPassHeader(ostream& out);
    void printWaitHeader(ostream& out);
    void printOpHeader(ostream& out);
    void printTripHeader(ostream& out);

    class AgencySystem {
    private:
        vector<Bus> busPark;
        priority_queue<Trip> schedulePQ;
        queue<WaitlistEntry> waitQueue;
        stack<Operation, vector<Operation>> opStack;

        int nextTripId;
        int nextWaitId;
        int nextOpId;

        bool findTripById(int tripId, Trip& outTrip) const;
        bool updateTripInPQ(const Trip& updated);
        bool popFirstWaiterForTrip(int tripId, WaitlistEntry& outEntry);
        bool chooseBusFromPark(Bus& outBus) const;

        void printBuses(ostream& out) const;
        void printTrips(ostream& out, int limit = 0) const;
        void printWaitlist(ostream& out) const;
        void printOperations(ostream& out) const;
        void printTripPassengers(int tripId) const;
        void manageTripPassengers(int tripId);

    public:
        AgencySystem();
        void initTwoWeekSchedule();
        void loadFromFiles();
        void saveToFiles() const;

        void menuBookingAndCancel();
        void menuSchedulePQ();
        void menuWaitlistQueue();
        void menuOperationsStack();
        void menuBusPark();
        void menuReports();
        void run();
    };

}
