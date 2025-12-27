# CryptoWatcher 🪙📈

CryptoWatcher is a C++ desktop application for real-time cryptocurrency tracking and portfolio management.  
The application fetches live crypto prices from an online API, displays them in a graphical user interface, and visualizes price history over time.

This project was developed as a **Final Project** and demonstrates usage of networking, multithreading, data persistence, and GUI programming in C++.

##Features

-  **Live price fetching** using HTTP (CoinGecko API)
-  **Background thread** for periodic data updates
-  **Graphical User Interface** built with **Dear ImGui**
-  **Price history graphs** over time
-  **Portfolio management** (holdings & total value)
-  **Persistence** using JSON file (`portfolio.json`)
-  **Search & filtering**
-  Dynamic watchlist (add/remove coins)
-  Modern dark UI theme

##  Technologies & Libraries

- **C++20**
- **CMake**
- **Dear ImGui** – GUI framework
- **GLFW + OpenGL** – windowing & rendering
- **cpp-httplib** – HTTP client
- **nlohmann/json** – JSON parsing & serialization
- **OpenSSL** – HTTPS support
- **std::thread / mutex / atomic** – multithreading & synchronization


##  Architecture Overview

- `ApiClient`  
  Handles HTTP requests and parses JSON responses from the crypto API.

- `App`  
  Core application logic:
  - Runs a background worker thread
  - Manages shared state with mutexes
  - Draws the ImGui user interface
  - Stores price history for graphs

- `Storage`  
  Reads and writes persistent data (`portfolio.json`).


## User Interface

The application UI includes:
- **Dashboard tab** – live prices, holdings, and portfolio value
- **Charts tab** – historical price graphs
- **Settings tab** – watchlist management
- Adjustable refresh interval
- Auto-save option for portfolio data


## Data Persistence

Portfolio data is saved locally in a JSON file:

Saved data includes:
- Watched coins
- Holdings per coin
- Refresh interval
- User preferences

The file is automatically loaded on startup.

## Build & Run Instructions

### Prerequisites
- CMake 3.20+
- C++ compiler with C++20 support
- OpenGL
- GLFW
- OpenSSL

### Build
bash
mkdir build
cd build
cmake ..
cmake --build .

## Run
./CryptoWatcher

