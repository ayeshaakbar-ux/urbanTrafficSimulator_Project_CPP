#include <iostream>
#include <string>
#include <limits>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <algorithm>
using namespace std;

// Urban Traffic Flow and Adaptive Signal Timing Simulator

const int DIRECTIONS = 4;
const int LANES = 2;
const int MAX_LANE_CAPACITY = 100;

const int TOTAL_GREEN_TIME = 60;
const int MIN_GREEN_TIME = 10;
const int MAX_GREEN_TIME = 50;

// One ordinary vehicle passes through each active lane every 2 seconds.
const int SECONDS_PER_VEHICLE = 2;

// On an open lane, up to this many ordinary vehicles may pass first.
// If the lane is blocked, every vehicle ahead must yield immediately.
const int MAX_CARS_ALLOWED_BEFORE_EMERGENCY = 5;

const int LOW_TRAFFIC_LIMIT = 10;
const int MODERATE_TRAFFIC_LIMIT = 25;

struct Road
{
    string direction;
    int vehicles[LANES];
    bool laneBlocked[LANES];
};

struct EmergencyVehicle
{
    bool present;
    string type;
    int direction;
    int lane;
    int positionInQueue;
    int ordinaryCarsPassedBefore;
    int ordinaryCarsYielded;
    bool cleared;
    bool accessDenied;
};

int getValidNumber(const string& message, int minimum, int maximum)
{
    int number;

    while (true)
    {
        cout << message;
        cin >> number;

        if (cin.fail())
        {
            cout << "Invalid input. Please enter a whole number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else if (number < minimum || number > maximum)
        {
            cout << "Please enter a number from "
                 << minimum << " to " << maximum << ".\n";
        }
        else
        {
            return number;
        }
    }
}

int calculateDirectionTraffic(Road roads[], int direction)
{
    int total = 0;

    for (int lane = 0; lane < LANES; lane++)
    {
        total += roads[direction].vehicles[lane];
    }

    return total;
}

int calculateRemainingTraffic(Road* roadPtr)
{
    int total = 0;

    for (int direction = 0; direction < DIRECTIONS; direction++)
    {
        Road* currentRoad = roadPtr + direction;

        for (int lane = 0; lane < LANES; lane++)
        {
            total += currentRoad->vehicles[lane];
        }
    }

    return total;
}

int calculateTotalArrivals(int arrivals[][LANES])
{
    int total = 0;

    for (int i = 0; i < DIRECTIONS; i++)
        for (int j = 0; j < LANES; j++)
            total += arrivals[i][j];

    return total;
}

int calculateTotalCleared(int cleared[][LANES])
{
    int total = 0;

    for (int i = 0; i < DIRECTIONS; i++)
        for (int j = 0; j < LANES; j++)
            total += cleared[i][j];

    return total;
}

// Transfer vehicles from a blocked lane into its adjacent open lane.
// Vehicles that do not fit remain in the blocked lane on the same road.
void transferVehiclesFromBlockedLane(
    Road roads[],
    int direction,
    int blockedLane,
    int& transferredThisRound)
{
    int receivingLane = 1 - blockedLane;

    if (!roads[direction].laneBlocked[blockedLane])
        return;

    if (roads[direction].laneBlocked[receivingLane])
    {
        cout << roads[direction].direction
             << ": both lanes are blocked; no diversion is possible.\n";
        return;
    }

    int waitingVehicles = roads[direction].vehicles[blockedLane];
    int availableSpace =
        MAX_LANE_CAPACITY - roads[direction].vehicles[receivingLane];

    if (waitingVehicles <= 0 || availableSpace <= 0)
        return;

    int transferred = min(waitingVehicles, availableSpace);

    roads[direction].vehicles[blockedLane] -= transferred;
    roads[direction].vehicles[receivingLane] += transferred;
    transferredThisRound += transferred;

    cout << roads[direction].direction << " Lane "
         << blockedLane + 1 << ": " << transferred
         << " vehicle(s) moved into Lane " << receivingLane + 1 << ".\n";

    if (roads[direction].vehicles[blockedLane] > 0)
    {
        cout << roads[direction].vehicles[blockedLane]
             << " vehicle(s) remain waiting in the blocked lane.\n";
    }
}

// Check every blocked lane and transfer as many vehicles as currently fit.
void processAllLaneDiversions(Road roads[], int& transferredThisRound)
{
    for (int direction = 0; direction < DIRECTIONS; direction++)
    {
        for (int lane = 0; lane < LANES; lane++)
        {
            if (roads[direction].laneBlocked[lane])
            {
                transferVehiclesFromBlockedLane(
                    roads, direction, lane, transferredThisRound);
            }
        }
    }
}

// Manage one accident event per round: report a new accident,
// clear an existing accident, or make no change.
void manageAccidents(Road roads[], int& transferredThisRound)
{
    cout << "\n========== ACCIDENT / LANE MANAGEMENT ==========\n";
    cout << "0. No change\n";
    cout << "1. Report an accident and block a lane\n";
    cout << "2. Clear an accident and reopen a lane\n";

    int choice = getValidNumber("Choose an option (0-2): ", 0, 2);

    if (choice == 0)
    {
        cout << "No accident status changed.\n";
        return;
    }

    int direction = -1;
    int lane = -1;

    if (choice == 1)
    {
        // When reporting a new accident, show all road directions.
        cout << "\nSelect road direction for the new accident:\n";
        for (int i = 0; i < DIRECTIONS; i++)
            cout << i + 1 << ". " << roads[i].direction << '\n';

        direction = getValidNumber("Direction (1-4): ", 1, 4) - 1;

        cout << "Select lane to block (1-2):\n";
        lane = getValidNumber("Lane: ", 1, 2) - 1;

        if (roads[direction].laneBlocked[lane])
        {
            cout << "That lane is already blocked.\n";
            return;
        }

        roads[direction].laneBlocked[lane] = true;

        cout << "\nAccident reported on " << roads[direction].direction
             << ", Lane " << lane + 1 << ".\n";
        cout << "Ordinary traffic cannot use this lane.\n";

        transferVehiclesFromBlockedLane(
            roads, direction, lane, transferredThisRound);
    }
    else
    {
        // When reopening, list only roads that actually have blocked lanes.
        int availableRoads[DIRECTIONS];
        int roadCount = 0;

        cout << "\nSelect a road to reopen:\n";
        for (int i = 0; i < DIRECTIONS; i++)
        {
            bool hasBlockedLane = false;
            for (int j = 0; j < LANES; j++)
            {
                if (roads[i].laneBlocked[j])
                {
                    hasBlockedLane = true;
                    break;
                }
            }

            if (hasBlockedLane)
            {
                availableRoads[roadCount] = i;
                cout << roadCount + 1 << ". " << roads[i].direction << '\n';
                roadCount++;
            }
        }

        if (roadCount == 0)
        {
            cout << "There are no blocked roads to reopen.\n";
            return;
        }

        int selectedRoad = getValidNumber(
            "Choose road (1-" + to_string(roadCount) + "): ",
            1, roadCount);
        direction = availableRoads[selectedRoad - 1];

        // On the selected road, show only the lanes that are blocked.
        int availableLanes[LANES];
        int laneCount = 0;
        cout << "\n" << roads[direction].direction
             << " has the following blocked lanes:\n";
        for (int j = 0; j < LANES; j++)
        {
            if (roads[direction].laneBlocked[j])
            {
                availableLanes[laneCount] = j;
                cout << laneCount + 1 << ". Lane " << j + 1 << '\n';
                laneCount++;
            }
        }

        int selectedLane = getValidNumber(
            "Choose lane (1-" + to_string(laneCount) + "): ",
            1, laneCount);
        lane = availableLanes[selectedLane - 1];

        roads[direction].laneBlocked[lane] = false;

        cout << "\nAccident cleared. " << roads[direction].direction
             << ", Lane " << lane + 1 << " is open again.\n";
        cout << "Vehicles already diverted to the other lane remain there.\n";
    }
}

int countOpenLanes(Road roads[])
{
    int openLanes = 0;

    for (int direction = 0; direction < DIRECTIONS; direction++)
        for (int lane = 0; lane < LANES; lane++)
            if (!roads[direction].laneBlocked[lane])
                openLanes++;

    return openLanes;
}

// If every lane is blocked, traffic cannot move. Let the user reopen
// at least one lane before the simulator continues.
bool restoreAtLeastOneOpenLane(Road roads[])
{
    if (countOpenLanes(roads) > 0)
        return true;

    cout << "\n!!!!!!!!!!!!!!!! ALL LANES ARE BLOCKED !!!!!!!!!!!!!!!!\n";
    cout << "No ordinary traffic can move, and no emergency vehicle has an accessible route.\n";
    cout << "The simulation is paused until at least one accident is cleared.\n";

    while (countOpenLanes(roads) == 0)
    {
        cout << "\nCurrently blocked lanes:\n";
        for (int direction = 0; direction < DIRECTIONS; direction++)
        {
            for (int lane = 0; lane < LANES; lane++)
            {
                cout << roads[direction].direction << " Lane " << lane + 1
                     << ": BLOCKED\n";
            }
        }

        cout << "\n1. Clear an accident and reopen a lane\n";
        cout << "0. End the simulation\n";
        int choice = getValidNumber("Choose an option (0-1): ", 0, 1);

        if (choice == 0)
        {
            cout << "Simulation ended because every lane remains blocked.\n";
            return false;
        }

        cout << "\nSelect the direction of the accident to clear:\n";
        for (int direction = 0; direction < DIRECTIONS; direction++)
            cout << direction + 1 << ". " << roads[direction].direction << '\n';

        int direction = getValidNumber("Direction (1-4): ", 1, 4) - 1;
        int lane = getValidNumber("Blocked lane to reopen (1-2): ", 1, 2) - 1;

        if (!roads[direction].laneBlocked[lane])
        {
            cout << "That lane is not blocked. Please select a blocked lane.\n";
            continue;
        }

        roads[direction].laneBlocked[lane] = false;
        cout << "Accident cleared. " << roads[direction].direction
             << " Lane " << lane + 1 << " is now OPEN.\n";
        cout << "Traffic simulation will resume.\n";
    }

    return true;
}

void enterTraffic(Road roads[], int arrivals[][LANES])
{
    cout << "\n========== ENTER NEW TRAFFIC ==========\n";
    cout << "Each lane can contain a maximum of "
         << MAX_LANE_CAPACITY << " vehicles.\n";

    for (int direction = 0; direction < DIRECTIONS; direction++)
    {
        cout << "\nDirection: " << roads[direction].direction << '\n';

        for (int lane = 0; lane < LANES; lane++)
        {
            arrivals[direction][lane] = 0;

            if (roads[direction].laneBlocked[lane])
            {
                cout << "Lane " << lane + 1
                     << " is blocked. No new vehicles can enter it.\n";
                continue;
            }

            int availableSpace =
                MAX_LANE_CAPACITY - roads[direction].vehicles[lane];

            if (availableSpace == 0)
            {
                cout << "Lane " << lane + 1
                     << " is full (100 vehicles). No new arrivals accepted.\n";
                continue;
            }

            string prompt = "Enter new vehicles for Lane ";
            prompt += to_string(lane + 1);
            prompt += " (0-";
            prompt += to_string(availableSpace);
            prompt += "): ";

            int newVehicles =
                getValidNumber(prompt, 0, availableSpace);

            roads[direction].vehicles[lane] += newVehicles;
            arrivals[direction][lane] = newVehicles;
        }
    }
}

void enterEmergencyVehicle(EmergencyVehicle& emergency, Road roads[])
{
    emergency = {false, "None", -1, -1, 0, 0, 0, false, false};

    cout << "\n========== EMERGENCY VEHICLE CHECK ==========\n";
    int choice = getValidNumber(
        "Is an emergency vehicle waiting? (1 = Yes, 0 = No): ", 0, 1);

    if (choice == 0)
    {
        cout << "No emergency vehicle reported.\n";
        return;
    }

    emergency.present = true;

    cout << "\n1. Ambulance\n2. Police Vehicle\n3. Fire Brigade\n";
    int typeChoice = getValidNumber("Select type (1-3): ", 1, 3);

    if (typeChoice == 1)
        emergency.type = "Ambulance";
    else if (typeChoice == 2)
        emergency.type = "Police Vehicle";
    else
        emergency.type = "Fire Brigade";

    cout << "\nSelect direction:\n";
    for (int i = 0; i < DIRECTIONS; i++)
        cout << i + 1 << ". " << roads[i].direction << '\n';

    emergency.direction =
        getValidNumber("Direction (1-4): ", 1, 4) - 1;

    emergency.lane = getValidNumber("Lane (1-2): ", 1, 2) - 1;

    // A blocked lane may still be accessible to an emergency vehicle.
    if (roads[emergency.direction].laneBlocked[emergency.lane])
    {
        cout << "\nThe selected lane is blocked by an accident.\n";
        cout << "Can the emergency vehicle physically access/pass this lane?\n";
        int access = getValidNumber("1 = Yes, 0 = No: ", 0, 1);

        if (access == 0)
        {
            int alternateLane = 1 - emergency.lane;

            if (!roads[emergency.direction].laneBlocked[alternateLane])
            {
                cout << "The adjacent lane is open. Can the emergency vehicle "
                     << "use Lane " << alternateLane + 1 << " instead?\n";
                int useAlternate =
                    getValidNumber("1 = Yes, 0 = No: ", 0, 1);

                if (useAlternate == 1)
                {
                    emergency.lane = alternateLane;
                    cout << "Emergency vehicle redirected to Lane "
                         << emergency.lane + 1 << ".\n";
                }
                else
                {
                    emergency.accessDenied = true;
                    cout << "The emergency vehicle cannot proceed on this road.\n";
                    return;
                }
            }
            else
            {
                emergency.accessDenied = true;
                cout << "Both lanes are blocked. The emergency vehicle cannot proceed.\n";
                return;
            }
        }
        else
        {
            cout << "Emergency access through the blocked lane is permitted.\n";
        }
    }

    int ordinaryVehicles =
        roads[emergency.direction].vehicles[emergency.lane];

    cout << "Ordinary vehicles in the selected lane: "
         << ordinaryVehicles << '\n';

    // An empty queue means the emergency vehicle is already at the front.
    if (ordinaryVehicles == 0)
    {
        emergency.positionInQueue = 1;
        cout << "The selected lane has no ordinary vehicles waiting.\n";
        cout << "No queue position is required; the emergency vehicle is at the front.\n";
    }
    else
    {
        emergency.positionInQueue = getValidNumber(
            "Enter emergency vehicle position (1 = front): ",
            1, ordinaryVehicles + 1);
    }

    int carsAhead = emergency.positionInQueue - 1;

    // In a blocked lane, even one vehicle ahead must yield immediately.
    if (roads[emergency.direction].laneBlocked[emergency.lane])
    {
        emergency.ordinaryCarsPassedBefore = 0;
        emergency.ordinaryCarsYielded = carsAhead;
    }
    else if (carsAhead <= MAX_CARS_ALLOWED_BEFORE_EMERGENCY)
    {
        emergency.ordinaryCarsPassedBefore = carsAhead;
        emergency.ordinaryCarsYielded = 0;
    }
    else
    {
        emergency.ordinaryCarsPassedBefore = 0;
        emergency.ordinaryCarsYielded = carsAhead;
    }

    cout << "Emergency vehicle registered successfully.\n";
}

void simulateEmergencyPriority(
    EmergencyVehicle& emergency,
    Road roads[],
    int cleared[][LANES])
{
    if (!emergency.present || emergency.accessDenied)
        return;

    int direction = emergency.direction;
    int lane = emergency.lane;

    cout << "\n========== EMERGENCY PRIORITY ACTIVATED ==========\n";
    cout << "Vehicle: " << emergency.type << '\n';
    cout << "Direction: " << roads[direction].direction << '\n';
    cout << "Lane: " << lane + 1 << '\n';

    if (emergency.ordinaryCarsPassedBefore > 0)
    {
        int carsToPass = emergency.ordinaryCarsPassedBefore;

        roads[direction].vehicles[lane] -= carsToPass;
        cleared[direction][lane] += carsToPass;

        cout << carsToPass
             << " ordinary vehicle(s) pass before the emergency vehicle.\n";
    }
    else if (emergency.ordinaryCarsYielded > 0)
    {
        cout << emergency.ordinaryCarsYielded
             << " ordinary vehicle(s) temporarily move aside.\n";
        cout << "They are not cleared or removed from the queue.\n";
    }
    else
    {
        cout << "The emergency vehicle is at the front of the queue.\n";
    }

    cout << "The path is clear. The " << emergency.type
         << " passes with priority in " << SECONDS_PER_VEHICLE
         << " seconds.\n";

    if (emergency.ordinaryCarsYielded > 0)
        cout << "The yielding vehicles return to their original positions "
             << "in the queue after it passes.\n";

    emergency.cleared = true;
}

void calculateSignalTiming(
    Road roads[],
    int& northSouthTime,
    int& eastWestTime)
{
    int northSouthTraffic = 0;
    int eastWestTraffic = 0;

    bool northSouthHasOpenLane = false;
    bool eastWestHasOpenLane = false;

    for (int direction = 0; direction < DIRECTIONS; direction++)
    {
        for (int lane = 0; lane < LANES; lane++)
        {
            if (!roads[direction].laneBlocked[lane])
            {
                if (direction == 0 || direction == 1)
                    northSouthHasOpenLane = true;
                else
                    eastWestHasOpenLane = true;
            }
        }
    }

    for (int direction = 0; direction < 2; direction++)
    {
        for (int lane = 0; lane < LANES; lane++)
            if (!roads[direction].laneBlocked[lane])
                northSouthTraffic += roads[direction].vehicles[lane];
    }

    for (int direction = 2; direction < 4; direction++)
    {
        for (int lane = 0; lane < LANES; lane++)
            if (!roads[direction].laneBlocked[lane])
                eastWestTraffic += roads[direction].vehicles[lane];
    }

    if (!northSouthHasOpenLane && !eastWestHasOpenLane)
    {
        northSouthTime = 0;
        eastWestTime = 0;
    }
    else if (!northSouthHasOpenLane)
    {
        northSouthTime = 0;
        eastWestTime = TOTAL_GREEN_TIME;
    }
    else if (!eastWestHasOpenLane)
    {
        northSouthTime = TOTAL_GREEN_TIME;
        eastWestTime = 0;
    }
    else if (northSouthTraffic == 0 && eastWestTraffic == 0)
    {
        northSouthTime = 30;
        eastWestTime = 30;
    }
    else if (northSouthTraffic == 0)
    {
        northSouthTime = 0;
        eastWestTime = TOTAL_GREEN_TIME;
    }
    else if (eastWestTraffic == 0)
    {
        northSouthTime = TOTAL_GREEN_TIME;
        eastWestTime = 0;
    }
    else
    {
        northSouthTime =
            (TOTAL_GREEN_TIME * northSouthTraffic) /
            (northSouthTraffic + eastWestTraffic);

        northSouthTime = max(MIN_GREEN_TIME,
                             min(MAX_GREEN_TIME, northSouthTime));

        eastWestTime = TOTAL_GREEN_TIME - northSouthTime;
    }
}

void simulatePhase(
    Road roads[],
    int firstDirection,
    int secondDirection,
    int greenTime,
    int cleared[][LANES])
{
    if (greenTime <= 0)
        return;

    int vehiclesThatCanPass = greenTime / SECONDS_PER_VEHICLE;
    int directions[2] = {firstDirection, secondDirection};

    for (int i = 0; i < 2; i++)
    {
        int direction = directions[i];

        for (int lane = 0; lane < LANES; lane++)
        {
            if (roads[direction].laneBlocked[lane])
                continue;

            int passed = min(
                roads[direction].vehicles[lane],
                vehiclesThatCanPass);

            roads[direction].vehicles[lane] -= passed;
            cleared[direction][lane] += passed;
        }
    }
}

string getCongestionStatus(int vehicles)
{
    if (vehicles == 0)
        return "CLEAR";
    if (vehicles <= LOW_TRAFFIC_LIMIT)
        return "LOW";
    if (vehicles <= MODERATE_TRAFFIC_LIMIT)
        return "MODERATE";
    return "HEAVY";
}

void displayReport(
    Road roads[],
    int arrivals[][LANES],
    int cleared[][LANES],
    int previousQueue[],
    int northSouthTime,
    int eastWestTime,
    int roundNumber,
    int transferredThisRound,
    EmergencyVehicle emergency)
{
    int totalPrevious = 0;
    int totalCleared = calculateTotalCleared(cleared);
    int totalArrivals = calculateTotalArrivals(arrivals);
    int totalRemaining = calculateRemainingTraffic(roads);

    for (int i = 0; i < DIRECTIONS; i++)
        totalPrevious += previousQueue[i];

    int totalAvailable = totalPrevious + totalArrivals;

    double throughput = 0.0;
    if (totalAvailable > 0)
        throughput = (static_cast<double>(totalCleared) /
                      totalAvailable) * 100.0;

    cout << fixed << setprecision(2);

    cout << "\n\n==========================================================================\n";
    cout << "                  URBAN TRAFFIC SIMULATION REPORT\n";
    cout << "==========================================================================\n";
    cout << "Round: " << roundNumber << '\n';

    cout << "\n------------------------- SIGNAL TIMING REPORT --------------------------\n";
    cout << "North-South green time: " << northSouthTime << " seconds\n";
    cout << "East-West green time  : " << eastWestTime << " seconds\n";
    cout << "Total green time      : "
         << northSouthTime + eastWestTime << " seconds\n";
    cout << "Vehicle clearance rate: 1 vehicle per "
         << SECONDS_PER_VEHICLE << " seconds per active lane\n";

    cout << "\n---------------------- EMERGENCY VEHICLE REPORT -------------------------\n";
    if (!emergency.present)
    {
        cout << "No emergency vehicle reported this round.\n";
    }
    else
    {
        cout << "Type       : " << emergency.type << '\n';
        if (emergency.direction >= 0)
        {
            cout << "Direction  : " << roads[emergency.direction].direction << '\n';
            cout << "Lane       : " << emergency.lane + 1 << '\n';
        }

        if (emergency.accessDenied)
            cout << "Status     : CANNOT PROCEED - ACCESS BLOCKED\n";
        else if (emergency.cleared)
            cout << "Status     : PASSED WITH PRIORITY\n";
        else
            cout << "Status     : WAITING\n";

        cout << "Ordinary cars passed before it: "
             << emergency.ordinaryCarsPassedBefore << '\n';
        cout << "Ordinary cars that yielded    : "
             << emergency.ordinaryCarsYielded << '\n';
    }

    cout << "\n---------------------- DIRECTION-WISE TRAFFIC ---------------------------\n";
    cout << left << setw(12) << "Direction"
         << right << setw(12) << "Previous"
         << setw(12) << "Arrivals"
         << setw(12) << "Cleared"
         << setw(12) << "Remaining"
         << "   Status\n";

    for (int direction = 0; direction < DIRECTIONS; direction++)
    {
        int directionArrivals = 0;
        int directionCleared = 0;

        for (int lane = 0; lane < LANES; lane++)
        {
            directionArrivals += arrivals[direction][lane];
            directionCleared += cleared[direction][lane];
        }

        int remaining = calculateDirectionTraffic(roads, direction);

        cout << left << setw(12) << roads[direction].direction
             << right << setw(12) << previousQueue[direction]
             << setw(12) << directionArrivals
             << setw(12) << directionCleared
             << setw(12) << remaining
             << "   " << getCongestionStatus(remaining) << '\n';
    }

    cout << "\n-------------------------- LANE-WISE REPORT -----------------------------\n";
    cout << left << setw(12) << "Direction"
         << setw(10) << "Lane"
         << setw(12) << "Status"
         << right << setw(12) << "Arrivals"
         << setw(12) << "Cleared"
         << setw(12) << "Remaining" << '\n';

    for (int direction = 0; direction < DIRECTIONS; direction++)
    {
        for (int lane = 0; lane < LANES; lane++)
        {
            cout << left << setw(12) << roads[direction].direction
                 << setw(10) << lane + 1
                 << setw(12) << (roads[direction].laneBlocked[lane]
                                      ? "BLOCKED" : "OPEN")
                 << right << setw(12) << arrivals[direction][lane]
                 << setw(12) << cleared[direction][lane]
                 << setw(12) << roads[direction].vehicles[lane] << '\n';
        }
    }

    cout << "\n----------------------- CONGESTION CONTROL REPORT -----------------------\n";

    int busiestTraffic = -1;
    int leastBusyTraffic = numeric_limits<int>::max();

    for (int direction = 0; direction < DIRECTIONS; direction++)
    {
        int roadTraffic = calculateDirectionTraffic(roads, direction);
        busiestTraffic = max(busiestTraffic, roadTraffic);
        leastBusyTraffic = min(leastBusyTraffic, roadTraffic);
    }

    cout << "Traffic condition by road (both lanes combined):\n";
    cout << left << setw(12) << "Road"
         << right << setw(16) << "Vehicles Waiting"
         << "   Congestion\n";

    for (int direction = 0; direction < DIRECTIONS; direction++)
    {
        int roadTraffic = calculateDirectionTraffic(roads, direction);
        cout << left << setw(12) << roads[direction].direction
             << right << setw(16) << roadTraffic
             << "   " << getCongestionStatus(roadTraffic) << '\n';
    }

    cout << "Busiest road(s): ";
    bool firstRoad = true;
    for (int direction = 0; direction < DIRECTIONS; direction++)
    {
        if (calculateDirectionTraffic(roads, direction) == busiestTraffic)
        {
            if (!firstRoad) cout << ", ";
            cout << roads[direction].direction;
            firstRoad = false;
        }
    }
    cout << " (" << busiestTraffic << " vehicles waiting)\n";

    cout << "Least busy road(s): ";
    firstRoad = true;
    for (int direction = 0; direction < DIRECTIONS; direction++)
    {
        if (calculateDirectionTraffic(roads, direction) == leastBusyTraffic)
        {
            if (!firstRoad) cout << ", ";
            cout << roads[direction].direction;
            firstRoad = false;
        }
    }
    cout << " (" << leastBusyTraffic << " vehicles waiting)\n";

    cout << "Congestion classification: CLEAR = 0, LOW = 1-"
         << LOW_TRAFFIC_LIMIT << ", MODERATE = "
         << LOW_TRAFFIC_LIMIT + 1 << "-" << MODERATE_TRAFFIC_LIMIT
         << ", HEAVY = above " << MODERATE_TRAFFIC_LIMIT << ".\n";
    cout << "Note: congestion levels use the simulator's defined thresholds.\n";

    cout << "\n-------------------------- ACCIDENT / DIVERSION -------------------------\n";
    cout << "Vehicles transferred between lanes this round: "
         << transferredThisRound << '\n';

    for (int direction = 0; direction < DIRECTIONS; direction++)
    {
        for (int lane = 0; lane < LANES; lane++)
        {
            if (roads[direction].laneBlocked[lane])
            {
                cout << roads[direction].direction << " Lane " << lane + 1
                     << " remains blocked; "
                     << roads[direction].vehicles[lane]
                     << " vehicle(s) are waiting there.\n";
            }
        }
    }

    cout << "\n-------------------------- OVERALL SUMMARY ------------------------------\n";
    cout << "Vehicles available : " << totalAvailable << '\n';
    cout << "Vehicles cleared   : " << totalCleared << '\n';
    cout << "Vehicles remaining : " << totalRemaining << '\n';
    cout << "Overall throughput : " << throughput << "%\n";
    cout << "==========================================================================\n";
}

int main()
{
    Road roads[DIRECTIONS] =
    {
        {"North", {0, 0}, {false, false}},
        {"South", {0, 0}, {false, false}},
        {"East",  {0, 0}, {false, false}},
        {"West",  {0, 0}, {false, false}}
    };

    int roundNumber = 1;
    int continueChoice = 1;

    cout << "==========================================================================\n";
    cout << "             URBAN TRAFFIC FLOW AND ADAPTIVE SIGNAL\n";
    cout << "                         TIMING SIMULATOR\n";
    cout << "==========================================================================\n";
    cout << "Maximum capacity per lane: " << MAX_LANE_CAPACITY << " vehicles\n";
    cout << "Clearance rate: 1 vehicle per " << SECONDS_PER_VEHICLE
         << " seconds per active lane\n";

    do
    {
        cout << "\n=========================== ROUND "
             << roundNumber << " ===========================\n";

        int previousQueue[DIRECTIONS] = {0};
        for (int i = 0; i < DIRECTIONS; i++)
            previousQueue[i] = calculateDirectionTraffic(roads, i);

        int arrivals[DIRECTIONS][LANES] = {0};
        int cleared[DIRECTIONS][LANES] = {0};
        int transferredThisRound = 0;

        // Update accident status before accepting new arrivals.
        manageAccidents(roads, transferredThisRound);

        // If every lane is blocked, pause until the user reopens one,
        // or let the user end the simulation safely.
        if (!restoreAtLeastOneOpenLane(roads))
            break;

        // Move waiting vehicles into any space available in adjacent lanes.
        processAllLaneDiversions(roads, transferredThisRound);

        // Accept new vehicles only after the current lane status is known.
        enterTraffic(roads, arrivals);

        // Emergency access and queue priority are checked after accidents,
        // diversions, and new traffic have been processed.
        EmergencyVehicle emergency;
        enterEmergencyVehicle(emergency, roads);

        // Emergency priority is handled before the ordinary signal cycle.
        simulateEmergencyPriority(emergency, roads, cleared);

        int northSouthTime = 0;
        int eastWestTime = 0;

        calculateSignalTiming(roads, northSouthTime, eastWestTime);

        cout << "\nAdaptive signal allocation:\n";
        cout << "North-South: " << northSouthTime << " seconds\n";
        cout << "East-West  : " << eastWestTime << " seconds\n";

        // Run the two signal phases.
        simulatePhase(roads, 0, 1, northSouthTime, cleared);
        simulatePhase(roads, 2, 3, eastWestTime, cleared);

        // Vehicles that have just left an open lane create space.
        // Transfer more vehicles from any blocked adjacent lane now.
        cout << "\nChecking blocked lanes for newly available space...\n";
        processAllLaneDiversions(roads, transferredThisRound);

        // Capture the report
ostringstream reportBuffer;

streambuf* originalCoutBuffer = cout.rdbuf();
cout.rdbuf(reportBuffer.rdbuf());

displayReport(
    roads,
    arrivals,
    cleared,
    previousQueue,
    northSouthTime,
    eastWestTime,
    roundNumber,
    transferredThisRound,
    emergency);

// Restore normal console output
cout.rdbuf(originalCoutBuffer);

// Display the report on screen
string reportText = reportBuffer.str();
cout << reportText;

// Save the report into a text file
ofstream reportFile("traffic_report.txt", ios::app);

if (reportFile.is_open())
{
    reportFile << reportText;
    reportFile.close();

    cout << "\nReport successfully saved to traffic_report.txt\n";
}
else
{
    cout << "\nError: Unable to open the report file.\n";
}

        continueChoice = getValidNumber(
            "\nRun another simulation round? (1 = Yes, 0 = No): ", 0, 1);

        if (continueChoice == 1)
            roundNumber++;

    } while (continueChoice == 1);

    cout << "\nThank you for using the Traffic Simulator!\n";
    cout << "Simulation ended.\n";

    return 0;
}