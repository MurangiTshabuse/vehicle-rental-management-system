#include "console.h"

#include <QTextStream>
#include <QFile>
#include <QVector>
#include <QStringList>

#include "vehicle.h"
#include "car.h"
#include "motorcycle.h"

// Console input and output streams.
// These are used instead of std::cin and std::cout because this is a Qt Core project.
QTextStream qin(stdin);
QTextStream qout(stdout);

// Name of the file where vehicle data will be saved.
const QString FILE_NAME = "vehicles.txt";

// Reads and validates integer input.
int readInt(QString prompt)
{
    int value;
    bool valid = false;

    do
    {
        qout << prompt;
        qout.flush();

        QString input = qin.readLine();
        value = input.toInt(&valid);

        if (!valid)
        {
            qout << "Invalid input. Please enter a whole number.\n";
        }

    } while (!valid);

    return value;
}

// Reads and validates decimal input.
double readDouble(QString prompt)
{
    double value;
    bool valid = false;

    do
    {
        qout << prompt;
        qout.flush();

        QString input = qin.readLine();
        value = input.toDouble(&valid);

        if (!valid)
        {
            qout << "Invalid input. Please enter a valid number.\n";
        }

    } while (!valid);

    return value;
}

// Reads text input and prevents the user from entering an empty value.
QString readNonEmptyString(QString prompt)
{
    QString input;

    do
    {
        qout << prompt;
        qout.flush();

        input = qin.readLine().trimmed();

        if (input.isEmpty())
        {
            qout << "Input cannot be empty.\n";
        }

    } while (input.isEmpty());

    return input;
}

// Searches for a vehicle by ID.
// Returns the index if found, otherwise returns -1.
int findVehicleIndexById(const QVector<Vehicle*>& vehicles, QString id)
{
    for (int i = 0; i < vehicles.size(); i++)
    {
        if (vehicles[i]->getId() == id)
        {
            return i;
        }
    }

    return -1;
}

// Checks whether an ID already exists.
bool idExists(const QVector<Vehicle*>& vehicles, QString id)
{
    return findVehicleIndexById(vehicles, id) != -1;
}

// Saves all vehicles to the text file.
void saveVehiclesToFile(const QVector<Vehicle*>& vehicles)
{
    QFile file(FILE_NAME);

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        qout << "Error: Could not save vehicles to file.\n";
        return;
    }

    QTextStream out(&file);

    for (int i = 0; i < vehicles.size(); i++)
    {
        out << vehicles[i]->toFileString() << "\n";
    }

    file.close();
}

// Loads vehicles from the text file when the program starts.
void loadVehiclesFromFile(QVector<Vehicle*>& vehicles)
{
    QFile file(FILE_NAME);

    // If the file does not exist, the program starts with an empty vehicle list.
    if (!file.exists())
    {
        return;
    }

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qout << "Error: Could not open vehicles file.\n";
        return;
    }

    QTextStream in(&file);

    while (!in.atEnd())
    {
        QString line = in.readLine().trimmed();

        if (line.isEmpty())
        {
            continue;
        }

        QStringList parts = line.split("|");

        QString type = parts[0];

        // File format:
        // Car|ID|Brand|Model|Price|IsRented|Doors|Seats
        if (type == "Car" && parts.size() == 8)
        {
            QString id = parts[1];
            QString brand = parts[2];
            QString model = parts[3];
            double price = parts[4].toDouble();
            bool isRented = parts[5].toInt();
            int doors = parts[6].toInt();
            int seats = parts[7].toInt();

            vehicles.append(new Car(id, brand, model, price, isRented, doors, seats));
        }
        // File format:
        // Motorcycle|ID|Brand|Model|Price|IsRented|EngineCC
        else if (type == "Motorcycle" && parts.size() == 7)
        {
            QString id = parts[1];
            QString brand = parts[2];
            QString model = parts[3];
            double price = parts[4].toDouble();
            bool isRented = parts[5].toInt();
            int engineCC = parts[6].toInt();

            vehicles.append(new Motorcycle(id, brand, model, price, isRented, engineCC));
        }
    }

    file.close();
}

// Adds either a car or motorcycle to the system.
void addVehicle(QVector<Vehicle*>& vehicles)
{
    qout << "\n--- Add Vehicle ---\n";
    qout << "1. Car\n";
    qout << "2. Motorcycle\n";

    int choice = readInt("Choose vehicle type: ");

    if (choice != 1 && choice != 2)
    {
        qout << "Invalid vehicle type.\n";
        return;
    }

    QString id;

    do
    {
        id = readNonEmptyString("Enter vehicle ID: ");

        if (idExists(vehicles, id))
        {
            qout << "Error: A vehicle with this ID already exists.\n";
        }

    } while (idExists(vehicles, id));

    QString brand = readNonEmptyString("Enter brand: ");
    QString model = readNonEmptyString("Enter model: ");
    double price = readDouble("Enter price per day: ");

    if (choice == 1)
    {
        int doors = readInt("Enter number of doors: ");
        int seats = readInt("Enter number of seats: ");

        vehicles.append(new Car(id, brand, model, price, false, doors, seats));

        qout << "Car added successfully.\n";
    }
    else
    {
        int engineCC = readInt("Enter engine capacity CC: ");

        vehicles.append(new Motorcycle(id, brand, model, price, false, engineCC));

        qout << "Motorcycle added successfully.\n";
    }

    saveVehiclesToFile(vehicles);
}

// Searches for a vehicle using its ID.
void searchVehicleById(const QVector<Vehicle*>& vehicles)
{
    qout << "\n--- Search Vehicle ---\n";

    QString id = readNonEmptyString("Enter vehicle ID: ");

    int index = findVehicleIndexById(vehicles, id);

    if (index == -1)
    {
        qout << "Vehicle not found.\n";
    }
    else
    {
        qout << vehicles[index]->toDisplayString() << "\n";
    }
}

// Displays every vehicle in the system.
void displayAllVehicles(const QVector<Vehicle*>& vehicles)
{
    qout << "\n--- All Vehicles ---\n";

    if (vehicles.isEmpty())
    {
        qout << "No vehicles available.\n";
        return;
    }

    for (int i = 0; i < vehicles.size(); i++)
    {
        qout << vehicles[i]->toDisplayString() << "\n";
    }
}

// Displays only vehicles that are not rented.
void displayAvailableVehicles(const QVector<Vehicle*>& vehicles)
{
    qout << "\n--- Available Vehicles ---\n";

    bool found = false;

    for (int i = 0; i < vehicles.size(); i++)
    {
        if (!vehicles[i]->getIsRented())
        {
            qout << vehicles[i]->toDisplayString() << "\n";
            found = true;
        }
    }

    if (!found)
    {
        qout << "No available vehicles found.\n";
    }
}

// Rents a vehicle if it exists and is available.
void rentVehicle(QVector<Vehicle*>& vehicles)
{
    qout << "\n--- Rent Vehicle ---\n";

    QString id = readNonEmptyString("Enter vehicle ID: ");

    int index = findVehicleIndexById(vehicles, id);

    if (index == -1)
    {
        qout << "Vehicle not found.\n";
        return;
    }

    if (vehicles[index]->getIsRented())
    {
        qout << "Error: This vehicle is already rented.\n";
        return;
    }

    vehicles[index]->setIsRented(true);

    saveVehiclesToFile(vehicles);

    qout << "Vehicle rented successfully.\n";
}

// Returns a vehicle if it exists and is currently rented.
void returnVehicle(QVector<Vehicle*>& vehicles)
{
    qout << "\n--- Return Vehicle ---\n";

    QString id = readNonEmptyString("Enter vehicle ID: ");

    int index = findVehicleIndexById(vehicles, id);

    if (index == -1)
    {
        qout << "Vehicle not found.\n";
        return;
    }

    if (!vehicles[index]->getIsRented())
    {
        qout << "Error: This vehicle is not currently rented.\n";
        return;
    }

    vehicles[index]->setIsRented(false);

    saveVehiclesToFile(vehicles);

    qout << "Vehicle returned successfully.\n";
}

// Displays the main menu.
void displayMenu()
{
    qout << "\n========== Vehicle Rental Management System ==========\n";
    qout << "1. Add vehicle\n";
    qout << "2. Search vehicle by ID\n";
    qout << "3. Display all vehicles\n";
    qout << "4. Display available vehicles only\n";
    qout << "5. Rent vehicle\n";
    qout << "6. Return vehicle\n";
    qout << "7. Exit\n";
}

// This is the main function for the console system.
// main.cpp calls this function to start the whole program.
void runVehicleRentalSystem()
{
    QVector<Vehicle*> vehicles;

    loadVehiclesFromFile(vehicles);

    int choice;

    do
    {
        displayMenu();

        choice = readInt("Enter your choice: ");

        switch (choice)
        {
        case 1:
            addVehicle(vehicles);
            break;

        case 2:
            searchVehicleById(vehicles);
            break;

        case 3:
            displayAllVehicles(vehicles);
            break;

        case 4:
            displayAvailableVehicles(vehicles);
            break;

        case 5:
            rentVehicle(vehicles);
            break;

        case 6:
            returnVehicle(vehicles);
            break;

        case 7:
            saveVehiclesToFile(vehicles);
            qout << "Vehicles saved. Exiting program...\n";
            break;

        default:
            qout << "Invalid choice. Please choose between 1 and 7.\n";
        }

    } while (choice != 7);

    // Delete all dynamically created vehicle objects.
    for (int i = 0; i < vehicles.size(); i++)
    {
        delete vehicles[i];
    }

    vehicles.clear();
}
