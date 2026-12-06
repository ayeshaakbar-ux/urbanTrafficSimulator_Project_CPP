#include <iostream>
#include <string>
#include <limits>
using namespace std;

// Project:Urban Traffic Flow and Adaptive Signal Timing Simulator

const int DIRECTIONS = 4;
const int LANES = 2;

const int TOTAL_GREEN_TIME = 60;
const int MIN_GREEN_TIME = 10;
const int MAX_GREEN_TIME = 50;

const int SECONDS_PER_VEHICLE = 3;

// Structure to store information about each road
struct Road
{
    string direction;
    int vehicles[LANES];
};

// Function to get a valid non-negative number
int getValidNumber(string message)
{
    int number;

    while (true)
    {
        cout << message;
        cin >> number;

        if (cin.fail() || number < 0 || number > 100000)
        {
            cout << "Invalid input. Enter a number from 0 to 100000.\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else
        {
            return number;
        }
    }
}

// Function to enter new vehicle arrivals
void enterTraffic(Road roads[])
{
    cout << "\n========== ENTER NEW TRAFFIC ==========\n";

    // Pointer to the first road in the array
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

            // Add new arrivals to the existing queue
            roadPointer[i].vehicles[j] += newVehicles;
        }
    }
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

    // If there are no vehicles, divide the time equally
    if (totalTraffic == 0)
    {
        northSouthTime = 30;
        eastWestTime = 30;
    }
    else
    {
        // Allocate green time proportionally
        northSouthTime =
            (TOTAL_GREEN_TIME * northSouthTraffic) / totalTraffic;

        // Apply minimum and maximum time limits
        if (northSouthTime < MIN_GREEN_TIME)
        {
            northSouthTime = MIN_GREEN_TIME;
        }

        if (northSouthTime > MAX_GREEN_TIME)
        {
            northSouthTime = MAX_GREEN_TIME;
        }

        // Remaining time goes to East-West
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
    // Each lane can pass one vehicle every 3 seconds
    int capacity = greenTime / SECONDS_PER_VEHICLE;

    int directions[2] = {firstDirection, secondDirection};

    for (int i = 0; i < 2; i++)
    {
        int direction = directions[i];

        for (int j = 0; j < LANES; j++)
        {
            if (roads[direction].vehicles[j] >= capacity)
            {
                cleared[direction][j] = capacity;
            }
            else
            {
                cleared[direction][j] =
                    roads[direction].vehicles[j];
            }

            // Remove cleared vehicles from the queue
            roads[direction].vehicles[j] -=
                cleared[direction][j];
        }
    }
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

// Function to display the traffic report
void displayReport(
    Road roads[],
    int cleared[][LANES],
    int northSouthTime,
    int eastWestTime,
    int roundNumber)
{
    cout << "\n\n============================================\n";
    cout << "          TRAFFIC SIMULATION REPORT\n";
    cout << "============================================\n";

    cout << "Round Number: " << roundNumber << endl;

    cout << "\nSIGNAL TIMING\n";
    cout << "North-South Green Time: "
         << northSouthTime << " seconds\n";

    cout << "East-West Green Time: "
         << eastWestTime << " seconds\n";

    cout << "\nVEHICLE MOVEMENT\n";

    cout << "\nDirection\tLane\tCleared\tRemaining\n";

    for (int i = 0; i < DIRECTIONS; i++)
    {
        for (int j = 0; j < LANES; j++)
        {
            cout << roads[i].direction << "\t\t"
                 << j + 1 << "\t"
                 << cleared[i][j] << "\t"
                 << roads[i].vehicles[j] << endl;
        }
    }

    cout << "\nCONGESTION ANALYSIS\n";

    int highestTraffic = -1;
    int lowestTraffic = 1000000000;

    string busiestDirection;
    string leastBusyDirection;

    for (int i = 0; i < DIRECTIONS; i++)
    {
        int traffic = calculateDirectionTraffic(roads, i);

        if (traffic > highestTraffic)
        {
            highestTraffic = traffic;
            busiestDirection = roads[i].direction;
        }

        if (traffic < lowestTraffic)
        {
            lowestTraffic = traffic;
            leastBusyDirection = roads[i].direction;
        }
    }

    cout << "Highest remaining traffic: "
         << busiestDirection << " (" << highestTraffic
         << " vehicles)\n";

    cout << "Lowest remaining traffic: "
         << leastBusyDirection << " (" << lowestTraffic
         << " vehicles)\n";

    cout << "\nTotal remaining vehicles: "
         << calculateRemainingTraffic(roads) << endl;

    if (calculateRemainingTraffic(roads) == 0)
    {
        cout << "Traffic Status: All queues are clear!\n";
    }
    else
    {
        cout << "Traffic Status: Vehicles are still waiting.\n";
    }

    cout << "============================================\n";
}

// Main function
int main()
{
    Road roads[DIRECTIONS] =
    {
        {"North", {0, 0}},
        {"South", {0, 0}},
        {"East",  {0, 0}},
        {"West",  {0, 0}}
    };

    int roundNumber = 1;
    int choice;

    cout << "============================================\n";
    cout << " URBAN TRAFFIC FLOW AND ADAPTIVE SIGNAL\n";
    cout << "             TIMING SIMULATOR\n";
    cout << "============================================\n";

    do
    {
        cout << "\n\n========== ROUND "
             << roundNumber << " ==========\n";

        // Enter traffic for the current round
        enterTraffic(roads);

        int northSouthTime;
        int eastWestTime;

        // Calculate signal timing
        calculateSignalTiming(
            roads,
            northSouthTime,
            eastWestTime
        );

        // Store cleared vehicles for reporting
        int cleared[DIRECTIONS][LANES] = {0};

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

        // Display the report
        displayReport(
            roads,
            cleared,
            northSouthTime,
            eastWestTime,
            roundNumber
        );

        cout << "\nDo you want to run another round?\n";
        cout << "Enter 1 for Yes or 0 for No: ";

        cin >> choice;

        while (cin.fail() || (choice != 0 && choice != 1))
        {
            cout << "Invalid choice. Enter 1 or 0: ";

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

    return 0;
}
