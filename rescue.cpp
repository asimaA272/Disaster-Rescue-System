#include <string>
#include <vector>
#include <memory>
#include <stdexcept>
#include <algorithm>
#include <emscripten/bind.h>

using namespace std;

class Victim {
    string name, condition;
public:
    Victim(string n, string c) : name(n), condition(c) {}
    string display() const { return name + " (" + condition + ")"; }
};

class Emergency {
protected:
    string id, location, description, status;
    int severity, victimCount;
public:
    Emergency(string i, string l, int s, int v, string d)
      : id(i), location(l), description(d), status("Registered"), severity(s), victimCount(v) {
        if (id.empty() || location.empty()) throw invalid_argument("ID and location are required.");
        if (severity < 1 || severity > 5) throw invalid_argument("Severity must be between 1 and 5.");
        if (victimCount < 0) throw invalid_argument("Victim count cannot be negative.");
    }
    virtual ~Emergency() = default;
    virtual string type() const = 0;
    virtual string advice() const = 0;
    int priority() const { return severity * 10 + victimCount * 2; }
    string getId() const { return id; }
    string getStatus() const { return status; }
    void setStatus(string s) { status = s; }
    string summary() const {
        return id + " | " + type() + " | " + location + " | Severity " +
          to_string(severity) + " | Victims " + to_string(victimCount) +
          " | Priority " + to_string(priority()) + " | " + status + " | " + advice();
    }
};

class FireEmergency : public Emergency {
public: using Emergency::Emergency;
    string type() const override { return "Fire"; }
    string advice() const override { return "Fire response team required"; }
};
class FloodEmergency : public Emergency {
public: using Emergency::Emergency;
    string type() const override { return "Flood"; }
    string advice() const override { return "Water-rescue support required"; }
};
class EarthquakeEmergency : public Emergency {
public: using Emergency::Emergency;
    string type() const override { return "Earthquake"; }
    string advice() const override { return "Structural assessment required"; }
};
class MedicalEmergency : public Emergency {
public: using Emergency::Emergency;
    string type() const override { return "Medical"; }
    string advice() const override { return "Medical response required"; }
};

class Vehicle {
protected:
    string id;
    bool available = true;
public:
    Vehicle(string i) : id(i) { if (id.empty()) throw invalid_argument("Vehicle ID is required."); }
    virtual ~Vehicle() = default;
    virtual string type() const = 0;
    string getId() const { return id; }
    bool isAvailable() const { return available; }
    void setAvailable(bool v) { available = v; }
    string summary() const { return id + " | " + type() + " | " + (available ? "Available" : "Assigned"); }
};
class Ambulance : public Vehicle { public: using Vehicle::Vehicle; string type() const override { return "Ambulance"; } };
class RescueTruck : public Vehicle { public: using Vehicle::Vehicle; string type() const override { return "Rescue Truck"; } };
class Helicopter : public Vehicle { public: using Vehicle::Vehicle; string type() const override { return "Helicopter"; } };

class RescueManager {
    vector<shared_ptr<Emergency>> emergencies;
    vector<shared_ptr<Vehicle>> vehicles;
    vector<string> victims;
public:
    void addEmergency(string id, string type, string location, int severity, int count, string desc) {
        for (auto &e : emergencies) if (e->getId() == id) throw invalid_argument("Duplicate emergency ID.");
        if (type == "Fire") emergencies.push_back(make_shared<FireEmergency>(id,location,severity,count,desc));
        else if (type == "Flood") emergencies.push_back(make_shared<FloodEmergency>(id,location,severity,count,desc));
        else if (type == "Earthquake") emergencies.push_back(make_shared<EarthquakeEmergency>(id,location,severity,count,desc));
        else if (type == "Medical") emergencies.push_back(make_shared<MedicalEmergency>(id,location,severity,count,desc));
        else throw invalid_argument("Choose Fire, Flood, Earthquake, or Medical.");
    }
    void addVictim(string name, string condition) {
        if (name.empty()) throw invalid_argument("Victim name is required.");
        victims.push_back(name + " — " + condition);
    }
    void addVehicle(string id, string type) {
        for (auto &v : vehicles) if (v->getId() == id) throw invalid_argument("Duplicate vehicle ID.");
        if (type == "Ambulance") vehicles.push_back(make_shared<Ambulance>(id));
        else if (type == "Rescue Truck") vehicles.push_back(make_shared<RescueTruck>(id));
        else if (type == "Helicopter") vehicles.push_back(make_shared<Helicopter>(id));
        else throw invalid_argument("Unknown vehicle type.");
    }
    void assignVehicle(string emergencyId, string vehicleId) {
        shared_ptr<Emergency> e;
        shared_ptr<Vehicle> v;
        for (auto &x : emergencies) if (x->getId() == emergencyId) e=x;
        for (auto &x : vehicles) if (x->getId() == vehicleId) v=x;
        if (!e || !v) throw invalid_argument("Emergency or vehicle ID not found.");
        if (!v->isAvailable()) throw invalid_argument("Vehicle is unavailable.");
        v->setAvailable(false); e->setStatus("Resource Assigned");
    }
    void startEmergency(string id) {
        for (auto &e : emergencies) if (e->getId()==id) {
            if (e->getStatus()=="Registered") throw invalid_argument("Assign a vehicle before starting.");
            e->setStatus("In Progress"); return;
        }
        throw invalid_argument("Emergency ID not found.");
    }
    void completeEmergency(string id) {
        bool found=false;
        for (auto &e : emergencies) if (e->getId()==id) { e->setStatus("Completed"); found=true; }
        if (!found) throw invalid_argument("Emergency ID not found.");
        // Release all vehicles when completing an operation in this teaching simulator.
        for (auto &v : vehicles) v->setAvailable(true);
    }
    vector<string> emergencyList() const {
        vector<string> out;
        for (auto &e : emergencies) out.push_back(e->summary());
        sort(out.begin(), out.end(), [](const string&a,const string&b){ return a>b; });
        return out;
    }
    vector<string> vehicleList() const {
        vector<string> out; for (auto &v : vehicles) out.push_back(v->summary()); return out;
    }
    vector<string> victimList() const { return victims; }
    int emergencyCount() const { return (int)emergencies.size(); }
    int vehicleCount() const { return (int)vehicles.size(); }
    int victimCount() const { return (int)victims.size(); }
    void clear() { emergencies.clear(); vehicles.clear(); victims.clear(); }
};

EMSCRIPTEN_BINDINGS(rescue_module) {
    using namespace emscripten;
    register_vector<string>("StringVector");
    class_<RescueManager>("RescueManager")
      .constructor<>()
      .function("addEmergency", &RescueManager::addEmergency)
      .function("addVictim", &RescueManager::addVictim)
      .function("addVehicle", &RescueManager::addVehicle)
      .function("assignVehicle", &RescueManager::assignVehicle)
      .function("startEmergency", &RescueManager::startEmergency)
      .function("completeEmergency", &RescueManager::completeEmergency)
      .function("emergencyList", &RescueManager::emergencyList)
      .function("vehicleList", &RescueManager::vehicleList)
      .function("victimList", &RescueManager::victimList)
      .function("emergencyCount", &RescueManager::emergencyCount)
      .function("vehicleCount", &RescueManager::vehicleCount)
      .function("victimCount", &RescueManager::victimCount)
      .function("clear", &RescueManager::clear);
}
