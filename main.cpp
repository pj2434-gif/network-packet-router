#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

class Packet;
class Host;
class Router;
class NetworkSimulator;

const int MAX_HOSTS = 10;
// 1. Packet Class: Represents the unit of data
class Packet {
private:
    string sourceIpAddress;
    string destinationIpAddress;
    int hops; // Tracks the number of devices/routers the packet has been through
    string data;

public:
    // Constructor
    Packet(string srcIP, string destIP, string payload) :
        sourceIpAddress(srcIP), destinationIpAddress(destIP), data(payload), hops(0) {
    }

    // Destructor 
    ~Packet() {
    }

    // Getters
    string getSourceIpAddress() const { return sourceIpAddress; }
    string getDestinationIpAddress() const { return destinationIpAddress; }
    int getHops() const { return hops; }
    string getData() const { return data; }

    //Setters
    void setSourceIpAddress(string ip) { sourceIpAddress = ip; }
    void setDestinationIpAddress(string ip) { destinationIpAddress = ip; }
    void setData(string payload) { data = payload; }

    // update hop count
    void incrementHops() {
        hops++;
    }

    // Utility function to print all packet details
    void printPacketInfo() const {
        cout << setw(8) << "Source IP: " << sourceIpAddress << endl;
        cout << setw(8) << "Dest IP: " << destinationIpAddress << endl;
        cout << setw(8) << "Hops: " << hops << endl;
        cout << setw(8) << "Data: " << data << endl;
    }
};

// 2. Router Class: Handles forwarding logic
class Router {
private:
    string routerIpAddress;
    Host* connectedHosts[MAX_HOSTS]; // Array of pointers to connected Host objects
    int hostCount;                   // Current number of valid hosts in the array

public:
    // Constructor: Initializes IP and clears the host array
    Router(string ip) : routerIpAddress(ip), hostCount(0) {
        for (int i = 0; i < MAX_HOSTS; ++i) {
            connectedHosts[i] = nullptr;
        }
    }

    // Destructor
    ~Router() {
        cout << "Router " << routerIpAddress << " shut down." << endl;
    }

    // Modifiers
    string getRouterIpAddress() const { return routerIpAddress; }
    void setRouterIpAddress(string ip) { routerIpAddress = ip; }

    // Function to add a host's pointer to the internal array
    void addHost(Host* aHost);
    void dropHost(Host* aHost) {
        cout << "Router " << routerIpAddress << " is removing a host from its list." << endl;
    }

    // packet handling
    void processPacket(Packet* packet);
};
// 3. Host Class: Represents an end device
class Host {
private:
    string ipAddress;
    Router* connectedRouter;

public:
    // Constructor
    Host(string ip) : ipAddress(ip), connectedRouter(nullptr) {}

    // Destructor
    ~Host() {
        cout << "---> Host " << ipAddress << " shut down." << endl;
    }

    string getIpAddress() const { return ipAddress; }
    void setIpAddress(string ip) { ipAddress = ip; }

    // Setter for the connection pointer
    void connectToRouter(Router* router) {
        connectedRouter = router;
    }

    // Initiates packet creation and transmission
    void sendPacket(string destinationIP, string data) {
        cout << "\n--- SCENARIO START: Host " << ipAddress << " initiates packet send. ---" << endl;

        // Dynamic Allocation: Host creates the new Packet on the heap
        Packet* newPacket = new Packet(ipAddress, destinationIP, data);

        // Hop 1: Packet leaves the host
        newPacket->incrementHops();

        cout << "Host " << ipAddress << " sent packet to Router " << connectedRouter->getRouterIpAddress() << "." << endl;

        if (connectedRouter != nullptr) {
            connectedRouter->processPacket(newPacket);
        }
        else {
            cout << "ERROR: Host is not connected to any router." << endl;
            // Immediate cleanup if connection is missing
            delete newPacket;
        }
    }

    // Handles incoming packet and cleanup for successful delivery
    void receivePacket(Packet* packet) {
        cout << "---> Host " << ipAddress << " received a packet." << endl;

        packet->printPacketInfo();

        // Memory Management: Host is the final recipient and must delete the packet
        delete packet;
        cout << "--- SCENARIO END: Packet successfully destroyed. ---" << endl;
    }
};
// Implementation for adding a host to the Router's internal array
void Router::addHost(Host* aHost) {
    if (hostCount < MAX_HOSTS) {
        connectedHosts[hostCount] = aHost;
        hostCount++;
    }
    else {
        cout << "ERROR: Router capacity full. Cannot register new host." << endl;
    }
}

// Implementation for packet processing and routing decision
void Router::processPacket(Packet* packet) {
    cout << "Router " << routerIpAddress << " received packet." << endl;

    // Hop 2: Packet enters the router
    packet->incrementHops();

    string targetIP = packet->getDestinationIpAddress();
    Host* destinationHost = nullptr;

    // check all connected hosts for a matching destination IP
    for (int i = 0; i < hostCount; ++i) {
        if (connectedHosts[i]->getIpAddress() == targetIP) {
            destinationHost = connectedHosts[i];
            break; // Destination found
        }
    }

    // Forwarding Decision
    if (destinationHost != nullptr) {
        cout << "Router " << routerIpAddress << " processed: Packet forwarded to " << targetIP << "." << endl;
        destinationHost->receivePacket(packet); // Hand over to receiving host
    }
    // Dropping Decision
    else {
        cout << "Router " << routerIpAddress << " processed: Destination " << targetIP << " not found, packet dropped." << endl;
        
        // Memory Management: Router must delete the packet if it drops it
        delete packet;
        cout << "--- SCENARIO END: Packet successfully destroyed. ---" << endl;
    }
}

// 4. NetworkSimulator Class: Orchestrates Setup and Scenarios
class NetworkSimulator {
private:
    Host hostA;
    Host hostB;
    Router router1;

public:
    // Constructor: Handles the mandatory network setup phase
    NetworkSimulator() :
        hostA("192.168.1.10"),
        hostB("192.168.1.20"),
        router1("192.168.1.1")
    {
        cout << "\n[SETUP] Network Element Creation Complete." << endl;
        cout << "Hosts: " << hostA.getIpAddress() << ", " << hostB.getIpAddress() << endl;
        cout << "Router: " << router1.getRouterIpAddress() << endl;

        // Establishing connections (Host to Router pointers)
        hostA.connectToRouter(&router1);
        hostB.connectToRouter(&router1);

        // Register hosts with the router (Router's internal array)
        router1.addHost(&hostA);
        router1.addHost(&hostB);
        cout << "[SETUP] Connections Established." << endl;
    }

    void runSimulation() {
        // Scenario 1: Successful communication (Host A -> Host B)
        hostA.sendPacket("192.168.1.20", "Hello from Host A! Successfully sent.");

        // Scenario 2: Successful communication (Host B -> Host A)
        hostB.sendPacket("192.168.1.10", "Reply from Host B. Back and Forth.");

        // Scenario 3: Failure scenario (Packet dropped by Router)
        hostA.sendPacket("192.168.1.30", "Packet to nowhere. Drop Test.");
    }

    // Destructor: Signals the end of the simulation, objects clean themselves up
    ~NetworkSimulator() {
        cout << "\nSimulation Finished. Starting Cleanup..." << endl;
    }
};

int main() {
    cout << "=========================================================" << endl;
    cout << "== Assignment 3: Computer Network Simulation (C++) ==" << endl;
    cout << "=========================================================" << endl;

    // Calling the Network Simulator
    NetworkSimulator simulator;

    // Run all required communication scenarios
    simulator.runSimulation();

    // The simulator object goes out of scope here, triggering its destructor 
    // and the destructors of hostA, hostB, and router1.
    return 0;
}