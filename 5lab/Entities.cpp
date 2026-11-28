#include "5lab.h"
#include <ctime>
#include <cstdlib>

using namespace std;

namespace Lab5 {

    const string BUS_BORDER  = "+----+--------------------+------------+-------+";
    const string PASS_BORDER = "+-------+----------------------+---------------+------------+--------+";
    const string WAIT_BORDER = "+------+------+-------------------+------------------+---------------+------------+";
    const string OP_BORDER   = "+------+------------+------+-------------------+----------------+-------+--------+";
    const string TRIP_BORDER = "+------+------------+-------+-------------------+------------+-------+-------+--------+";

    void printBusHeader(ostream& out) {
        out << BUS_BORDER << "\n"
            << "| " << pad("№", 2)
            << " | " << pad("Модель автобуса", 18)
            << " | " << pad("Госномер", 10)
            << " | " << pad("Места", 5) << " |\n"
            << BUS_BORDER << "\n";
    }

    void printPassHeader(ostream& out) {
        out << PASS_BORDER << "\n"
            << "| " << pad("Место", 5)
            << " | " << pad("ФИО пассажира", 20)
            << " | " << pad("Телефон", 13)
            << " | " << pad("Паспорт", 10)
            << " | " << pad("Оплата", 6) << " |\n"
            << PASS_BORDER << "\n";
    }

    void printWaitHeader(ostream& out) {
        out << WAIT_BORDER << "\n"
            << "| " << pad("ID", 4)
            << " | " << pad("Рейс", 4)
            << " | " << pad("Направление", 17)
            << " | " << pad("Клиент", 16)
            << " | " << pad("Телефон", 13)
            << " | " << pad("Паспорт", 10) << " |\n"
            << WAIT_BORDER << "\n";
    }

    void printOpHeader(ostream& out) {
        out << OP_BORDER << "\n"
            << "| " << pad("ID", 4)
            << " | " << pad("Операция", 10)
            << " | " << pad("Рейс", 4)
            << " | " << pad("Направление", 17)
            << " | " << pad("Клиент", 14)
            << " | " << pad("Место", 5)
            << " | " << pad("Сумма", 6) << " |\n"
            << OP_BORDER << "\n";
    }

    void printTripHeader(ostream& out) {
        out << TRIP_BORDER << "\n"
            << "| " << pad("ID", 4)
            << " | " << pad("Дата", 10)
            << " | " << pad("Время", 5)
            << " | " << pad("Направление", 17)
            << " | " << pad("Автобус", 10)
            << " | " << pad("Места", 5)
            << " | " << pad("Цена", 5)
            << " | " << pad("Статус", 6) << " |\n"
            << TRIP_BORDER << "\n";
    }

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

    string formatTime(int h, int m) {
        return (h < 10 ? "0" : "") + to_string(h) + ":" + (m < 10 ? "0" : "") + to_string(m);
    }

    string currentDateStr() {
        int dummy = 0;
        return datePlusDays(0, dummy);
    }

    string datePlusDays(int daysOffset, int& outSortKey) {
        time_t now = time(nullptr) + (time_t)daysOffset * 86400;
        tm t;
#ifdef _MSC_VER
        localtime_s(&t, &now);
#else
        t = *localtime(&now);
#endif
        char buf[11];
        strftime(buf, sizeof(buf), "%d.%m.%Y", &t);
        outSortKey = (t.tm_year + 1900) * 10000 + (t.tm_mon + 1) * 100 + t.tm_mday;
        return string(buf);
    }

    int makeDateKey(const string& dateStr) {
        if (dateStr.length() < 10) return 0;
        int d = atoi(dateStr.substr(0, 2).c_str());
        int m = atoi(dateStr.substr(3, 2).c_str());
        int y = atoi(dateStr.substr(6, 4).c_str());
        return y * 10000 + m * 100 + d;
    }

    void splitLine(const string& line, vector<string>& parts, int maxParts) {
        parts.clear();
        size_t start = 0;
        while ((int)parts.size() < maxParts - 1) {
            size_t pos = line.find(';', start);
            if (pos == string::npos) break;
            parts.push_back(line.substr(start, pos - start));
            start = pos + 1;
        }
        parts.push_back(line.substr(start));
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
            cout << "Ошибка! Введите целое число от " << minVal << " до " << maxVal << ".\n";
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
            cout << "Ошибка! Введите число от " << formatFloat(minVal, 2) << " до " << formatFloat(maxVal, 2) << ".\n";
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
            for (int i = 0; i < (int)s.length(); i++) {
                if (s[i] == ';') s[i] = ',';
            }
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

    ostream& operator<<(ostream& out, const Bus& b) {
        out << pad(b.model, 18) << " | " << pad(b.plateNumber, 10) << " | " << pad(to_string(b.capacity), 5) << " |";
        return out;
    }

    ostream& operator<<(ostream& out, const Passenger& p) {
        out << "| " << pad(to_string(p.seatNumber), 5)
            << " | " << pad(p.fullName, 20)
            << " | " << pad(p.phone, 13)
            << " | " << pad(p.passport, 10)
            << " | " << pad(formatFloat(p.paidPrice, 2), 6) << " |";
        return out;
    }

    ostream& operator<<(ostream& out, const WaitlistEntry& w) {
        out << "| " << pad(to_string(w.waitId), 4)
            << " | " << pad(to_string(w.tripId), 4)
            << " | " << pad(w.direction, 17)
            << " | " << pad(w.clientName, 16)
            << " | " << pad(w.phone, 13)
            << " | " << pad(w.passport, 10) << " |";
        return out;
    }

    ostream& operator<<(ostream& out, const Operation& op) {
        out << "| " << pad(to_string(op.opId), 4)
            << " | " << pad(op.opType, 10)
            << " | " << pad(to_string(op.tripId), 4)
            << " | " << pad(op.direction, 17)
            << " | " << pad(op.clientName, 14)
            << " | " << pad(to_string(op.seatNumber), 5)
            << " | " << pad(formatFloat(op.amount, 2), 6) << " |";
        return out;
    }

    int Trip::findFreeSeat() const {
        for (int s = 1; s <= capacity; s++) {
            bool busy = false;
            for (int i = 0; i < (int)passengers.size(); i++) {
                if (passengers[i].getSeatNumber() == s) { busy = true; break; }
            }
            if (!busy) return s;
        }
        return -1;
    }

    bool Trip::addPassenger(const Passenger& p) {
        if (isFull()) return false;
        passengers.push_back(p);
        return true;
    }

    bool Trip::removePassengerByPassportOrSeat(const string& key, int seatNum, Passenger& removed) {
        for (int i = 0; i < (int)passengers.size(); i++) {
            if ((seatNum > 0 && passengers[i].getSeatNumber() == seatNum) ||
                (!key.empty() && passengers[i].getPassport() == key)) {
                removed = passengers[i];
                passengers.erase(passengers.begin() + i);
                return true;
            }
        }
        return false;
    }

    void Trip::sortPassengers(int mode) {
        for (int i = 0; i < (int)passengers.size(); i++) {
            for (int j = i + 1; j < (int)passengers.size(); j++) {
                bool needSwap = false;
                if (mode == 1) needSwap = (passengers[j].getSeatNumber() < passengers[i].getSeatNumber());
                else if (mode == 2) needSwap = (passengers[j].getFullName() < passengers[i].getFullName());
                else needSwap = (passengers[j].getFullName() > passengers[i].getFullName());
                if (needSwap) {
                    Passenger tmp = passengers[i];
                    passengers[i] = passengers[j];
                    passengers[j] = tmp;
                }
            }
        }
    }

    float Trip::getRevenue() const {
        float sum = 0.0f;
        for (int i = 0; i < (int)passengers.size(); i++) sum += passengers[i].getPaidPrice();
        return sum;
    }

    ostream& operator<<(ostream& out, const Trip& t) {
        string seats = to_string(t.getBookedCount()) + "/" + to_string(t.capacity);
        string status = t.isFull() ? "Забит" : "Своб.";
        out << "| " << pad(to_string(t.tripId), 4)
            << " | " << pad(t.date, 10)
            << " | " << pad(formatTime(t.depHour, t.depMin), 5)
            << " | " << pad(t.direction, 17)
            << " | " << pad(t.busPlate, 10)
            << " | " << pad(seats, 5)
            << " | " << pad(formatFloat(t.price, 2), 5)
            << " | " << pad(status, 6) << " |";
        return out;
    }

    bool operator<(const Trip& a, const Trip& b) {
        if (a.dateKey != b.dateKey) return a.dateKey > b.dateKey;
        int ta = a.depHour * 60 + a.depMin;
        int tb = b.depHour * 60 + b.depMin;
        if (ta != tb) return ta > tb;
        return a.tripId > b.tripId;
    }

    bool operator>(const Trip& a, const Trip& b) {
        if (a.dateKey != b.dateKey) return a.dateKey < b.dateKey;
        int ta = a.depHour * 60 + a.depMin;
        int tb = b.depHour * 60 + b.depMin;
        if (ta != tb) return ta < tb;
        return a.tripId < b.tripId;
    }

    vector<WaitlistEntry> queueToVec(queue<WaitlistEntry> q) {
        vector<WaitlistEntry> v;
        while (!q.empty()) { v.push_back(q.front()); q.pop(); }
        return v;
    }

    queue<WaitlistEntry> vecToQueue(const vector<WaitlistEntry>& v) {
        queue<WaitlistEntry> q;
        for (int i = 0; i < (int)v.size(); i++) q.push(v[i]);
        return q;
    }

    vector<Operation> stackToVec(stack<Operation, vector<Operation>> s) {
        vector<Operation> v;
        while (!s.empty()) { v.push_back(s.top()); s.pop(); }
        return v;
    }

    stack<Operation, vector<Operation>> vecToStack(const vector<Operation>& v) {
        stack<Operation, vector<Operation>> s;
        for (int i = (int)v.size() - 1; i >= 0; i--) s.push(v[i]);
        return s;
    }

    vector<Trip> pqToVec(priority_queue<Trip> pq) {
        vector<Trip> v;
        while (!pq.empty()) { v.push_back(pq.top()); pq.pop(); }
        return v;
    }

    priority_queue<Trip> vecToPq(const vector<Trip>& v) {
        priority_queue<Trip> pq;
        for (int i = 0; i < (int)v.size(); i++) pq.push(v[i]);
        return pq;
    }

}
