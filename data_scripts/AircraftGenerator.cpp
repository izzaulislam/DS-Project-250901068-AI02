#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

int main()
{
    int sizes[4] = {10000, 25000, 50000, 100000};

    string airlines[5] = {"PIA", "Emirates", "Qatar Airways", "Turkish Airlines", "AirBlue"};
    string types[5] = {"Boeing 777", "Airbus A320", "Boeing 737", "Airbus A350", "Boeing 787"};
    string statuses[4] = {"Waiting", "Landed", "Delayed", "Departed"};

    srand(time(0));

    for (int s = 0; s < 4; s++)
    {
        string filename = "aircraft_" + to_string(sizes[s]) + ".csv";
        ofstream file(filename);

        if (!file.is_open())
        {
            cout << "Could not create " << filename << endl;
            return 1;
        }

        file << "AircraftID,Airline,AircraftType,Priority,ArrivalTime,Runway,Status\n";

        for (int i = 1; i <= sizes[s]; i++)
        {
            int id = 10000 + i;
            string airline = airlines[rand() % 5];
            string type = types[rand() % 5];
            int priority = 1 + rand() % 5;
            long long arrivalTime = 1734500000 + rand() % 1000000;
            int runway = 1 + rand() % 4;
            string status = statuses[rand() % 4];

            file << id << "," << airline << "," << type << ","
                 << priority << "," << arrivalTime << ","
                 << runway << "," << status << "\n";
        }

        file.close();
        cout << filename << " created successfully!" << endl;
    }

    return 0;
}