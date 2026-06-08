# Object-Oriented Network Routing Simulator

### 📝 Overview
An object-oriented C++ simulation designed to replicate data network layers. The framework models hardware components (Hosts, Routers, and Packets) as individual classes interacting via pointer maps, capturing multi-hop data delivery mechanics, routing tables, and transmission failure handlings.

### 🚀 Key Features
* **Strict Object-Oriented Modeling:** Implements explicit architectural boundaries mapping physical hardware systems directly into software classes (`Packet`, `Router`, `Host`).
* **Advanced Memory Management:** Showcases proper heap resource allocations and pointer safety, leveraging cascading class destructors (`~Host`, `~Router`) to prevent application memory leaks.
* **Simulated Network Topology:** Evaluates data transactions through discrete validation scenarios: successful routing, multi-hop confirmation, and packet drop routines.

### 🛠️ Tech Stack & Concepts
* **Language:** C++
* **Concepts:** Object-Oriented Programming (OOP), Heap Allocation, Pointer Manipulation, Multi-class Association, Deterministic State Simulation

