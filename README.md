# Urban Traffic Flow and Adaptive Signal Timing Simulator

## 1. Project Overview

The Urban Traffic Flow and Adaptive Signal Timing Simulator is a C++ console-based project that simulates traffic management at a four-way road intersection.

The program collects the number of vehicles waiting in each lane, calculates traffic demand, and allocates green-light time according to the traffic volume in the North-South and East-West directions.

Its purpose is to demonstrate how programming concepts can be used to model and analyse a real-world traffic management problem.

## 2. Project Objectives

- Simulate traffic flow at a four-way intersection.
- Manage vehicle queues in eight lanes.
- Calculate traffic demand in different directions.
- Allocate green-light time according to traffic demand.
- Simulate vehicles passing through the intersection.
- Carry forward vehicles that remain in queues.
- Generate a traffic report after each round.

## 3. Main Features

### 3.1 Four-Way Intersection
The simulator represents four directions:
- North
- South
- East
- West

Each direction has two lanes, making eight lanes in total.

### 3.2 Vehicle Input
The user enters the number of new vehicles arriving in each lane.

New vehicles are added to the existing queue.

### 3.3 Adaptive Signal Timing
The program calculates the total traffic in two groups:
- North-South
- East-West

Green-light time is allocated according to traffic demand.

### 3.4 Vehicle Movement Simulation
The simulator calculates how many vehicles can pass during each green-light phase.

Each lane can pass one vehicle every three seconds of green time.

### 3.5 Remaining Traffic
Vehicles that cannot pass during a signal phase remain in their queues and are carried forward to the next round.

### 3.6 Traffic Report
After every round, the program displays:
- Round number
- Green-light time for both signal groups
- Vehicles cleared from each lane
- Vehicles remaining in each lane
- Busiest direction
- Least busy direction
- Total remaining vehicles
- Overall traffic status

### 3.7 Multiple Rounds
The user can run the simulation repeatedly. The program maintains the remaining vehicle queues between rounds.

## 4. Signal Timing Rules

The simulator follows these predefined rules:

| Rule | Value |
|---|---:|
| Total green-light time | 60 seconds |
| Minimum green-light time | 10 seconds |
| Maximum green-light time | 50 seconds |
| Vehicle clearance rate | 1 vehicle per 3 seconds |
| Number of directions | 4 |
| Lanes per direction | 2 |
| Total lanes | 8 |

North and South receive green signals together.

East and West receive green signals together.

If there are no vehicles, both groups receive 30 seconds of green time.

## 5. Programming Concepts Used

This project demonstrates the following C++ concepts:

| Concept | Application |
|---|---|
| Structures | The `Road` structure stores road information and vehicle queues. |
| Arrays | Arrays store the four roads, two lanes per road, and cleared vehicle counts. |
| Pointers | A pointer is used to access the road array. |
| Functions | Separate functions perform input, calculations, simulation, and reporting. |
| Loops | Loops process directions, lanes, and multiple simulation rounds. |
| Conditional Statements | Conditions validate input and determine signal timing and vehicle movement. |
| References | Reference parameters return calculated signal timings from a function. |
| Input Validation | Invalid and negative vehicle counts are rejected. |

## 6. Project Structure

```text
urbanTrafficSimulator_Project_CPP/
│
├── main.cpp
├── README.md
├── .gitignore
```

## 7. How to Compile and Run

### Requirements
- A C++ compiler such as MinGW (G++).
- Visual Studio Code or another C++ editor.

### Compile

Open a terminal in the project folder and execute:

```bash
g++ -std=c++11 main.cpp -o traffic_simulator
```

### Run on Windows

```bash
traffic_simulator.exe
```

### Run on Linux or macOS

```bash
./traffic_simulator
```

## 8. How to Use the Program

1. Run the program.
2. Enter the number of new vehicles for each lane.
3. The program calculates the traffic demand.
4. It allocates green-light time to North-South and East-West.
5. The simulator calculates how many vehicles pass through.
6. A traffic report is displayed.
7. Enter 1 to run another round or 0 to exit.

## 9. Project Scope and Limitations

This project is an educational simulation and does not control real traffic signals.

The current version:
- Simulates straight-through traffic only.
- Uses predefined vehicle clearance rates.


## 10. Future Improvements

Possible future improvements include:
- Emergency vehicle priority.
- Pedestrian crossing simulation.
- Accident and road-closure simulation.
- Traffic full report.
- Saving and loading simulation sessions.

## 11. Conclusion

The Urban Traffic Flow and Adaptive Signal Timing Simulator demonstrates how C++ programming concepts can be applied to a practical traffic management problem.

By using structures, arrays, pointers, functions, loops, and conditional statements, the project simulates vehicle queues and adaptive signal timing at a four-way intersection.

The project also provides an opportunity to understand how computational logic can help analyse traffic flow and manage congestion.

---

**Project:** Urban Traffic Flow and Adaptive Signal Timing Simulator  
**Language:** C++  
**Course:** Computer Programming  
**Level:** First Semester Undergraduate Project
