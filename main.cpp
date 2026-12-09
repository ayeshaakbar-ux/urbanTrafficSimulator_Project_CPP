#include <iostream>
#include <string>
#include <limits>
#include <iomanip>
using namespace std;

// Project: Urban Traffic Flow and Adaptive Signal Timing Simulator

const int DIRECTIONS = 4;
const int LANES = 2;

const int TOTAL_GREEN_TIME = 60;
const int MIN_GREEN_TIME = 10;
const int MAX_GREEN_TIME = 50;

const int SECONDS_PER_VEHICLE = 3;

// Congestion thresholds
const int LOW_TRAFFIC_LIMIT = 10;
const int MODERATE_TRAFFIC_LIMIT = 25;

// Structure to store information about each road
struct Road
{
    string direction;
    int vehicles[LANES];
};

// Structure to store emergency vehicle information
struct EmergencyVehicle
{
    bool present;
    string type;
    int direction;
    int lane;
    int ordinaryCarsAhead;
    int ordinaryCarsPassedBefore;
    int ordinaryCarsYielded;
    bool cleared;
};

// Function to get a valid number within a specified range
int getValidNumber(string message, int minimum = 0, int maximum = 100000)
{
    int number;

    while (true)
    {
        cout << message;
        cin >> number;

        if (cin.fail() || number < minimum || number > maximum)
        {
            cout << "Invalid input. Enter a number from "
                << minimum << " to " << maximum << ".\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else
        {
            return number;
        }
    }
}

// Function to enter emergency vehicle information
void enterEmergencyVehicle(EmergencyVehicle& emergency, Road roads[])
{
    cout << "\n========== EMERGENCY VEHICLE CHECK ==========\n";
    cout << "Is an emergency vehicle waiting?\n";

    int choice = getValidNumber("Enter 1 for YES or 0 for NO: ", 0, 1);

    emergency.present = (choice == 1);
    emergency.cleared = false;
    emergency.ordinaryCarsAhead = 0;
    emergency.ordinaryCarsPassedBefore = 0;
    emergency.ordinaryCarsYielded = 0;

    if (!emergency.present)
    {
        emergency.type = "None";
        emergency.direction = -1;
        emergency.lane = -1;
        cout << "No emergency vehicle reported.\n";
        return;
    }

    cout << "\nSelect emergency vehicle type:\n";
    cout << "1. Ambulance\n";
    cout << "2. Police Vehicle\n";
    cout << "3. Fire Brigade\n";

    int typeChoice = getValidNumber("Enter your choice (1-3): ", 1, 3);

    if (typeChoice == 1)
        emergency.type = "Ambulance";
    else if (typeChoice == 2)
        emergency.type = "Police Vehicle";
    else
        emergency.type = "Fire Brigade";

    cout << "\nSelect the road direction:\n";

    for (int i = 0; i < DIRECTIONS; i++)
    {
        cout << i + 1 << ". " << roads[i].direction << endl;
    }

    int directionChoice =
        getValidNumber("Enter direction (1-4): ", 1, DIRECTIONS);

    emergency.direction = directionChoice - 1;

    cout << "\nSelect the lane:\n";

    int laneChoice = getValidNumber("Enter lane (1-2): ", 1, LANES);
    emergency.lane = laneChoice - 1;

    int vehiclesInLane =
        roads[emergency.direction].vehicles[emergency.lane];

    cout << "\nThere are " << vehiclesInLane
        << " ordinary vehicles currently waiting in this lane.\n";

    cout << "Enter the emergency vehicle's position in the queue.\n";
    cout << "Position 1 means the emergency vehicle is at the front.\n";
    cout << "Position 2 means 1 ordinary car is ahead, and so on.\n";

    int maximumPosition = vehiclesInLane + 1;

    int emergencyPosition = getValidNumber(
        "Enter emergency vehicle queue position: ", 1, maximumPosition);

    emergency.ordinaryCarsAhead = emergencyPosition - 1;

    cout << "\nEmergency vehicle registered successfully.\n";

    cout << emergency.type << " waiting on "
        << roads[emergency.direction].direction
        << ", Lane " << emergency.lane + 1 << ".\n";

    cout << "Ordinary cars ahead of it: "
        << emergency.ordinaryCarsAhead << endl;
}

// Function to calculate total vehicles in a direction
int calculateDirectionTraffic(Road* roads, int direction)
{
    int total = 0;

    for (int i = 0; i < LANES; i++)
    {
        total += roads[direction].vehicles[i];
    }

    return total;
}

// Function to calculate total remaining vehicles
int calculateRemainingTraffic(Road roads[])
{
    int total = 0;

    for (int i = 0; i < DIRECTIONS; i++)
    {
        for (int j = 0; j < LANES; j++)
        {
            total += roads[i].vehicles[j];
        }
    }

    return total;
}

// Function to enter new vehicle arrivals
void enterTraffic(Road roads[], int arrivals[][LANES])
{
    cout << "\n========== ENTER NEW TRAFFIC ==========\n";

    Road* roadPointer = roads;

    for (int i = 0; i < DIRECTIONS; i++)
    {
        cout << "\nDirection: " << roadPointer[i].direction << endl;

        for (int j = 0; j < LANES; j++)
        {
            string message = "Enter new vehicles in Lane ";
            message += to_string(j + 1);
            message += ": ";

            int newVehicles = getValidNumber(message);

            arrivals[i][j] = newVehicles;

            // Add new arrivals to existing queue
            roadPointer[i].vehicles[j] += newVehicles;
        }
    }
}

// Function to calculate total vehicles cleared
int calculateTotalCleared(int cleared[][LANES])
{
    int total = 0;

    for (int i = 0; i < DIRECTIONS; i++)
    {
        for (int j = 0; j < LANES; j++)
        {
            total += cleared[i][j];
        }
    }

    return total;
}

// Function to calculate total new arrivals
int calculateTotalArrivals(int arrivals[][LANES])
{
    int total = 0;

    for (int i = 0; i < DIRECTIONS; i++)
    {
        for (int j = 0; j < LANES; j++)
        {
            total += arrivals[i][j];
        }
    }

    return total;
}

// Function to calculate adaptive green-light timing
void calculateSignalTiming(
    Road roads[],
    int& northSouthTime,
    int& eastWestTime)
{
    int northSouthTraffic =
        calculateDirectionTraffic(roads, 0) +
        calculateDirectionTraffic(roads, 1);

    int eastWestTraffic =
        calculateDirectionTraffic(roads, 2) +
        calculateDirectionTraffic(roads, 3);

    int totalTraffic = northSouthTraffic + eastWestTraffic;

    if (totalTraffic == 0)
    {
        northSouthTime = 30;
        eastWestTime = 30;
    }
    else
    {
        northSouthTime =
            (TOTAL_GREEN_TIME * northSouthTraffic) / totalTraffic;

        if (northSouthTime < MIN_GREEN_TIME)
        {
            northSouthTime = MIN_GREEN_TIME;
        }

        if (northSouthTime > MAX_GREEN_TIME)
        {
            northSouthTime = MAX_GREEN_TIME;
        }

        eastWestTime = TOTAL_GREEN_TIME - northSouthTime;
    }
}

// Function to simulate vehicles passing through a signal phase
void simulatePhase(
    Road roads[],
    int firstDirection,
    int secondDirection,
    int greenTime,
    int cleared[][LANES])
{
    int capacity = greenTime / SECONDS_PER_VEHICLE;

    int directions[2] = { firstDirection, secondDirection };

    for (int i = 0; i < 2; i++)
    {
        int direction = directions[i];

        for (int j = 0; j < LANES; j++)
        {
            int vehiclesToClear = roads[direction].vehicles[j];

            if (vehiclesToClear > capacity)
            {
                vehiclesToClear = capacity;
            }

            cleared[direction][j] += vehiclesToClear;

            roads[direction].vehicles[j] -= vehiclesToClear;
        }
    }
}

// Function to give an emergency vehicle priority before normal traffic
void simulateEmergencyPriority(
    EmergencyVehicle& emergency,
    Road roads[],
    int cleared[][LANES])
{
    if (!emergency.present)
    {
        return;
    }

    cout << "\n========== EMERGENCY PRIORITY ACTIVATED ==========\n";
    cout << "All other traffic movements are temporarily held.\n";
    cout << "Priority signal: GREEN\n";
    cout << "Direction: " << roads[emergency.direction].direction << endl;
    cout << "Lane: " << emergency.lane + 1 << endl;
    cout << "Emergency vehicle: " << emergency.type << endl;
    cout << "Ordinary cars ahead: " << emergency.ordinaryCarsAhead << endl;

    int& waitingVehicles =
        roads[emergency.direction].vehicles[emergency.lane];

    // Five or fewer ordinary cars pass before the emergency vehicle.
    if (emergency.ordinaryCarsAhead <= 5)
    {
        emergency.ordinaryCarsPassedBefore = emergency.ordinaryCarsAhead;

        cout << "\nThere are 5 or fewer cars ahead.\n";
        cout << "They will pass through the green signal first.\n";

        if (emergency.ordinaryCarsPassedBefore > 0)
        {
            cout << emergency.ordinaryCarsPassedBefore
                << " ordinary cars pass through the green signal first.\n";
        }

        // Remove these cars from the queue and count them as cleared.
        waitingVehicles -= emergency.ordinaryCarsPassedBefore;

        cleared[emergency.direction][emergency.lane] +=
            emergency.ordinaryCarsPassedBefore;
    }
    else
    {
        // More than five cars move aside temporarily.
        emergency.ordinaryCarsYielded = emergency.ordinaryCarsAhead;

        cout << "\nThere are more than 5 cars ahead.\n";

        cout << emergency.ordinaryCarsYielded
            << " ordinary cars move aside to make way for the emergency vehicle.\n";

        cout << "The lane is now clear for the emergency vehicle.\n";
        cout << "The ordinary cars are temporarily yielding; "
            << "they are NOT counted as cleared.\n";
    }

    cout << "\nNow the " << emergency.type << " passes.\n";

    cout << "Emergency vehicle clearance time: "
        << SECONDS_PER_VEHICLE << " seconds (estimated).\n";

    emergency.cleared = true;

    cout << "Emergency vehicle has passed successfully.\n";

    if (emergency.ordinaryCarsYielded > 0)
    {
        cout << "\nThe " << emergency.ordinaryCarsYielded
            << " ordinary cars return from the side/corner "
            << "to their lane queue.\n";

        cout << "They remain waiting and may be cleared during "
            << "the normal signal cycle.\n";
    }

    cout << "Emergency priority has ended.\n";

    cout << "The program will now identify the busiest direction "
        << "and resume adaptive traffic management.\n";
}

// Function to determine congestion status
string getCongestionStatus(int vehicles)
{
    if (vehicles == 0)
    {
        return "CLEAR";
    }
    else if (vehicles <= LOW_TRAFFIC_LIMIT)
    {
        return "LOW";
    }
    else if (vehicles <= MODERATE_TRAFFIC_LIMIT)
    {
        return "MODERATE";
    }
    else
    {
        return "HEAVY";
    }
}

// Function to display the complete traffic report
void displayReport(
    Road roads[],
    int cleared[][LANES],
    int arrivals[][LANES],
    int previousQueue[],
    int northSouthTime,
    int eastWestTime,
    int roundNumber,
    EmergencyVehicle emergency)
{
    int totalPrevious = 0;
    int totalArrivals = calculateTotalArrivals(arrivals);
    int totalCleared = calculateTotalCleared(cleared);
    int totalRemaining = calculateRemainingTraffic(roads);

    for (int i = 0; i < DIRECTIONS; i++)
    {
        totalPrevious += previousQueue[i];
    }

    int totalAvailable = totalPrevious + totalArrivals;

    double overallThroughput = 0.0;

    if (totalAvailable > 0)
    {
        overallThroughput =
            (static_cast<double>(totalCleared) / totalAvailable) * 100;
    }

    cout << fixed << setprecision(2);

    cout << "\n\n";
    cout << "==========================================================================\n";
    cout << "                  URBAN TRAFFIC SIMULATION REPORT\n";
    cout << "==========================================================================\n";

    cout << "Round Number: " << roundNumber << endl;

    // ------------------------------------------------
    // 1. SIGNAL TIMING REPORT
    // ------------------------------------------------

    cout << "\n";
    cout << "------------------------- SIGNAL TIMING REPORT --------------------------\n";

    cout << left
        << setw(22) << "Signal Phase"
        << setw(18) << "Green Time"
        << "Status\n";

    cout << "--------------------------------------------------------------------------\n";

    cout << left
        << setw(22) << "North-South"
        << setw(18) << northSouthTime
        << "GREEN\n";

    cout << left
        << setw(22) << "East-West"
        << setw(18) << eastWestTime
        << "GREEN\n";

    cout << "--------------------------------------------------------------------------\n";

    cout << "North-South Phase Total : "
        << northSouthTime << " seconds\n";

    cout << "East-West Phase Total   : "
        << eastWestTime << " seconds\n";

    cout << "Total Green Time        : "
        << northSouthTime + eastWestTime << " seconds\n";

    // ------------------------------------------------
    // 2. EMERGENCY VEHICLE PRIORITY REPORT
    // ------------------------------------------------

    cout << "\n";
    cout << "---------------------- EMERGENCY VEHICLE REPORT -------------------------\n";

    if (emergency.present)
    {
        cout << "Emergency Vehicle Type     : " << emergency.type << endl;
        cout << "Road Direction             : " << roads[emergency.direction].direction << endl;
        cout << "Lane                       : " << emergency.lane + 1 << endl;

        cout << "Ordinary Cars Ahead        : "
            << emergency.ordinaryCarsAhead << endl;

        cout << "Ordinary Cars Passed First : "
            << emergency.ordinaryCarsPassedBefore << endl;

        cout << "Ordinary Cars Yielded      : "
            << emergency.ordinaryCarsYielded << endl;

        int estimatedClearanceTime =
            (emergency.ordinaryCarsPassedBefore + 1) * SECONDS_PER_VEHICLE;

        cout << "Priority Clearance         : "
            << estimatedClearanceTime << " seconds (estimated)\n";

        if (emergency.cleared)
            cout << "Emergency Status           : PASSED WITH PRIORITY\n";
        else
            cout << "Emergency Status           : WAITING\n";
    }
    else
    {
        cout << "No emergency vehicle was reported in this round.\n";
    }

    cout << "--------------------------------------------------------------------------\n";

    // ------------------------------------------------
    // 3. DIRECTION-WISE TRAFFIC SUMMARY
    // ------------------------------------------------

    cout << "\n";
    cout << "---------------------- DIRECTION-WISE TRAFFIC SUMMARY -------------------\n";

    cout << left
        << setw(12) << "Direction"
        << right
        << setw(10) << "Previous"
        << setw(10) << "Arrivals"
        << setw(10) << "Available"
        << setw(10) << "Cleared"
        << setw(11) << "Remaining"
        << setw(11) << "Throughput"
        << "   Status\n";

    cout << "--------------------------------------------------------------------------\n";

    int highestTraffic = -1;
    int lowestTraffic = 1000000000;

    string busiestDirection;
    string leastBusyDirection;

    int maximumLaneQueue = -1;
    string maximumQueueDirection;
    int maximumQueueLane = 0;

    int directionCleared[DIRECTIONS] = { 0 };

    for (int i = 0; i < DIRECTIONS; i++)
    {
        int directionArrivals = 0;
        int directionAvailable = 0;

        for (int j = 0; j < LANES; j++)
        {
            directionArrivals += arrivals[i][j];
            directionCleared[i] += cleared[i][j];
        }

        directionAvailable = previousQueue[i] + directionArrivals;

        int remaining = calculateDirectionTraffic(roads, i);

        double directionThroughput = 0.0;

        if (directionAvailable > 0)
        {
            directionThroughput =
                (static_cast<double>(directionCleared[i])
                    / directionAvailable) * 100;
        }

        cout << left << setw(12) << roads[i].direction
            << right
            << setw(10) << previousQueue[i]
            << setw(10) << directionArrivals
            << setw(10) << directionAvailable
            << setw(10) << directionCleared[i]
            << setw(11) << remaining
            << setw(10) << directionThroughput << "%"
            << "   " << getCongestionStatus(remaining)
            << endl;

        if (remaining > highestTraffic)
        {
            highestTraffic = remaining;
            busiestDirection = roads[i].direction;
        }

        if (remaining < lowestTraffic)
        {
            lowestTraffic = remaining;
            leastBusyDirection = roads[i].direction;
        }
    }

    cout << "--------------------------------------------------------------------------\n";

    cout << left << setw(12) << "TOTAL"
        << right
        << setw(10) << totalPrevious
        << setw(10) << totalArrivals
        << setw(10) << totalAvailable
        << setw(10) << totalCleared
        << setw(11) << totalRemaining
        << setw(10) << overallThroughput << "%"
        << endl;

    // ------------------------------------------------
    // 4. LANE-WISE TRAFFIC REPORT
    // ------------------------------------------------

    cout << "\n";
    cout << "-------------------------- LANE-WISE TRAFFIC REPORT ----------------------\n";

    cout << left
        << setw(14) << "Direction"
        << setw(10) << "Lane"
        << setw(12) << "Arrivals"
        << setw(12) << "Cleared"
        << setw(12) << "Remaining"
        << "Status\n";

    cout << "--------------------------------------------------------------------------\n";

    for (int i = 0; i < DIRECTIONS; i++)
    {
        for (int j = 0; j < LANES; j++)
        {
            cout << left
                << setw(14) << roads[i].direction
                << setw(10) << j + 1
                << setw(12) << arrivals[i][j]
                << setw(12) << cleared[i][j]
                << setw(12) << roads[i].vehicles[j]
                << getCongestionStatus(roads[i].vehicles[j])
                << endl;

            if (roads[i].vehicles[j] > maximumLaneQueue)
            {
                maximumLaneQueue = roads[i].vehicles[j];
                maximumQueueDirection = roads[i].direction;
                maximumQueueLane = j + 1;
            }
        }
    }

    // ------------------------------------------------
    // 5. CONGESTION ANALYSIS
    // ------------------------------------------------

    cout << "\n";
    cout << "---------------------------- CONGESTION ANALYSIS -------------------------\n";

    cout << "Busiest Direction       : "
        << busiestDirection << " (" << highestTraffic
        << " vehicles)\n";

    cout << "Least Busy Direction    : "
        << leastBusyDirection << " (" << lowestTraffic
        << " vehicles)\n";

    if (maximumLaneQueue > 0)
    {
        cout << "Largest Lane Queue      : "
            << maximumQueueDirection
            << ", Lane " << maximumQueueLane
            << " (" << maximumLaneQueue << " vehicles)\n";
    }
    else
    {
        cout << "Largest Lane Queue      : No waiting vehicles\n";
    }

    cout << "Total Remaining Traffic : "
        << totalRemaining << " vehicles\n";

    // ------------------------------------------------
    // 6. OVERALL INTERSECTION STATUS
    // ------------------------------------------------

    cout << "\n";
    cout << "------------------------ OVERALL INTERSECTION STATUS --------------------\n";

    if (totalRemaining == 0)
    {
        cout << "Traffic Status       : ALL QUEUES CLEAR\n";
        cout << "Congestion Level     : CLEAR\n";
    }
    else
    {
        cout << "Traffic Status       : VEHICLES ARE STILL WAITING\n";

        if (highestTraffic > MODERATE_TRAFFIC_LIMIT)
        {
            cout << "Congestion Level     : HEAVY\n";
        }
        else if (highestTraffic > LOW_TRAFFIC_LIMIT)
        {
            cout << "Congestion Level     : MODERATE\n";
        }
        else
        {
            cout << "Congestion Level     : LOW\n";
        }
    }

    cout << "Vehicles Available  : " << totalAvailable << endl;
    cout << "Vehicles Cleared    : " << totalCleared << endl;
    cout << "Vehicles Remaining  : " << totalRemaining << endl;

    cout << "Overall Throughput  : " << overallThroughput << "%\n";

    cout << "==========================================================================\n";
    cout << "                       END OF TRAFFIC REPORT\n";
    cout << "==========================================================================\n";
}

// Main function
int main()
{
    Road roads[DIRECTIONS] =
    {
        { "North",{ 0, 0 } },
        { "South",{ 0, 0 } },
        { "East",{ 0, 0 } },
        { "West",{ 0, 0 } }
    };

    int roundNumber = 1;
    int choice;

    EmergencyVehicle emergency =
    { false, "None", -1, -1, 0, 0, 0, false };

    cout << "==========================================================================\n";
    cout << "             URBAN TRAFFIC FLOW AND ADAPTIVE SIGNAL\n";
    cout << "                         TIMING SIMULATOR\n";
    cout << "==========================================================================\n";

    do
    {
        cout << "\n\n=========================== ROUND "
            << roundNumber << " ===========================\n";

        // Store previous queue for each direction
        int previousQueue[DIRECTIONS] = { 0 };

        for (int i = 0; i < DIRECTIONS; i++)
        {
            previousQueue[i] =
                calculateDirectionTraffic(roads, i);
        }

        // Store new arrivals separately
        int arrivals[DIRECTIONS][LANES] = { 0 };

        // Enter new ordinary traffic
        enterTraffic(roads, arrivals);

        // Check whether an emergency vehicle is waiting
        enterEmergencyVehicle(emergency, roads);

        // Store ordinary vehicles cleared during this round.
        int cleared[DIRECTIONS][LANES] = { 0 };

        // Give the emergency vehicle's lane priority before normal traffic.
        simulateEmergencyPriority(emergency, roads, cleared);

        int northSouthTime;
        int eastWestTime;

        // Calculate adaptive signal timing
        calculateSignalTiming(
            roads,
            northSouthTime,
            eastWestTime
        );

        // North and South signal phase
        simulatePhase(
            roads,
            0,
            1,
            northSouthTime,
            cleared
        );

        // East and West signal phase
        simulatePhase(
            roads,
            2,
            3,
            eastWestTime,
            cleared
        );

        // Display complete traffic report
        displayReport(
            roads,
            cleared,
            arrivals,
            previousQueue,
            northSouthTime,
            eastWestTime,
            roundNumber,
            emergency
        );

        // Ask whether to continue
        cout << "\nWould you like to run another simulation round?\n";
        cout << "Enter 1 for YES or 0 for NO: ";

        cin >> choice;

        while (cin.fail() || (choice != 0 && choice != 1))
        {
            cout << "Invalid choice. Please enter 1 or 0: ";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cin >> choice;
        }

        if (choice == 1)
        {
            roundNumber++;
        }

    } while (choice == 1);

    cout << "\nThank you for using the Traffic Simulator!\n";
    cout << "Simulation completed successfully.\n";

    return 0;
}
