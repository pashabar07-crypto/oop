#include "6lab.h"

using namespace std;

namespace Lab6 {

    string pad(const string& s, int width) {
        int len = 0;
        int cutByte = (int)s.length();
        for (int i = 0; i < (int)s.length(); i++) {
            if ((s[i] & 0xC0) != 0x80) {
                if (len == width) { cutByte = i; break; }
                len++;
            }
        }
        if (cutByte < (int)s.length()) return s.substr(0, cutByte);
        return s + string(width - len, ' ');
    }

    string formatFloat(float val, int decimals) {
        int mult = 1;
        for (int i = 0; i < decimals; i++) mult *= 10;
        int scaled = (int)(val * mult + (val >= 0.0f ? 0.5f : -0.5f));
        int intPart = scaled / mult;
        int fracPart = scaled % mult;
        if (fracPart < 0) fracPart = -fracPart;
        string fracStr = to_string(fracPart);
        while ((int)fracStr.length() < decimals) fracStr = "0" + fracStr;
        return to_string(intPart) + "." + fracStr;
    }

    int readInt(const string& prompt, int minVal, int maxVal) {
        int val;
        while (true) {
            cout << prompt;
            if (cin >> val && val >= minVal && val <= maxVal) {
                cin.ignore(10000, '\n');
                return val;
            }
            if (cin.eof()) return minVal;
            cout << "Ошибка ввода! Введите целое число от " << minVal << " до " << maxVal << ".\n";
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }

    float readFloat(const string& prompt, float minVal, float maxVal) {
        float val;
        while (true) {
            cout << prompt;
            if (cin >> val && val >= minVal && val <= maxVal) {
                cin.ignore(10000, '\n');
                return val;
            }
            if (cin.eof()) return minVal;
            cout << "Ошибка ввода! Введите число от " << formatFloat(minVal, 2) << " до " << formatFloat(maxVal, 2) << ".\n";
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }

    string readStr(const string& prompt) {
        string s;
        while (true) {
            cout << prompt;
            if (!getline(cin, s)) return "";
            while (!s.empty() && (s[0] == ' ' || s[0] == '\t')) s.erase(0, 1);
            while (!s.empty() && (s.back() == ' ' || s.back() == '\t')) s.pop_back();
            if (!s.empty()) return s;
            cout << "Строка не может быть пустой!\n";
        }
    }

    bool readStrOrBack(const string& prompt, string& out) {
        string s = readStr(prompt);
        if (s.empty() || s == "0") return false;
        out = s;
        return true;
    }

    void Vehicle::printRow(ostream& out) const {
        out << "| " << pad(to_string(id), 4)
            << " | " << pad(getKindName(), 14)
            << " | " << pad(model, 18)
            << " | " << pad(plate, 11)
            << " | " << pad(to_string(capacity), 5) << " |\n";
    }

    Vehicle* makeVehicle(VehicleType type, int id, const string& plate) {
        switch (type) {
        case VEH_MINIBUS: return new Minibus(id, plate);
        case VEH_CITYBUS: return new CityBus(id, plate);
        case VEH_COACH:   return new CoachBus(id, plate);
        default:          return nullptr;
        }
    }

    void RouteBase::printRow(ostream& out) const {
        out << "| " << pad(to_string(id), 4)
            << " | " << pad(getRouteKind(), 14)
            << " | " << pad(fromCity, 10)
            << " | " << pad(toCity, 10)
            << " | " << pad(to_string((int)distance), 5)
            << " | " << pad(formatFloat(baseFare, 2), 6) << " |\n";
    }

    vector<RouteTypeEntry>& RouteBase::getRegistry() {
        static vector<RouteTypeEntry> registry;
        return registry;
    }

    void RouteBase::registerRouteType(const string& name, RouteFactory fn) {
        vector<RouteTypeEntry>& reg = getRegistry();
        for (int i = 0; i < (int)reg.size(); i++) {
            if (reg[i].typeName == name) return;
        }
        RouteTypeEntry entry;
        entry.typeId = (int)reg.size();
        entry.typeName = name;
        entry.factory = fn;
        reg.push_back(entry);
    }

    RouteBase* RouteBase::createRoute(int typeId) {
        vector<RouteTypeEntry>& reg = getRegistry();
        if (typeId < 0 || typeId >= (int)reg.size()) return nullptr;
        RouteFactory fn = reg[typeId].factory;
        return fn();
    }

    void Trip::printRow(ostream& out, const string& busPlate, int soldSeats, int maxSeats) const {
        string seatsStr = to_string(soldSeats) + "/" + to_string(maxSeats);
        out << "| " << pad(to_string(id), 4)
            << " | " << pad(getScheduleKind(), 13)
            << " | " << pad(direction, 17)
            << " | " << pad(depDate, 10)
            << " | " << pad(depTime, 5)
            << " | " << pad(busPlate, 11)
            << " | " << pad(seatsStr, 6)
            << " | " << pad(formatFloat(price, 2), 6)
            << " | " << pad(getStatusName(), 12) << " |\n";
    }

    RegularTicket::RegularTicket(const RegularTicketSpec* spec)
        : TicketBase(spec->id, spec->tripId, spec->passengerName, spec->route, spec->basePrice),
          seatNumber(spec->seatNumber) {}

    DiscountTicket::DiscountTicket(const DiscountTicketSpec* spec)
        : TicketBase(spec->id, spec->tripId, spec->passengerName, spec->route,
                     spec->basePrice * (100 - spec->discountPercent) / 100.0f),
          discountPercent(spec->discountPercent), docNumber(spec->docNumber) {}

    VipTicket::VipTicket(const VipTicketSpec* spec)
        : TicketBase(spec->id, spec->tripId, spec->passengerName, spec->route,
                     spec->basePrice * 1.2f + (spec->extraLuggage ? 5.0f : 0.0f)),
          extraLuggage(spec->extraLuggage) {}

    void TicketBase::printRow(ostream& out) const {
        out << "| " << pad(to_string(id), 4)
            << " | " << pad(to_string(tripId), 5)
            << " | " << pad(getCategory(), 9)
            << " | " << pad(passengerName, 17)
            << " | " << pad(route, 17)
            << " | " << pad(formatFloat(finalPrice, 2), 6)
            << " | " << pad(getDetails(), 18) << " |\n";
    }

    TicketBase* makeTicket(const TicketSpec* spec) {
        switch (spec->ticketKind()) {
        case TKT_REGULAR:  return new RegularTicket(static_cast<const RegularTicketSpec*>(spec));
        case TKT_DISCOUNT: return new DiscountTicket(static_cast<const DiscountTicketSpec*>(spec));
        case TKT_VIP:      return new VipTicket(static_cast<const VipTicketSpec*>(spec));
        default:           return nullptr;
        }
    }

    void DispatchPoint::printRow(ostream& out, const BoardingSheet* doc, int paxCount) const {
        out << "| " << pad(to_string(id), 4)
            << " | " << pad(to_string(tripId), 5)
            << " | " << pad(getTerminalName(), 16)
            << " | " << pad(city, 9)
            << " | " << pad(to_string(platform), 3)
            << " | " << pad(to_string(paxCount), 4)
            << " | " << pad(doc ? doc->getPassType() : "-", 16)
            << " | " << pad(doc ? doc->getAccessRule() : "-", 20) << " |\n";
    }

}
